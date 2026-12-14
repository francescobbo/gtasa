// The intro movies (movies\Logo.mpg, GTAtitles.mpg): a stand-in for the DirectShow graph that
// PlayMovieInWindow (src/platform/PlatformHelpers.cpp) builds, so src/ stays as it is.
// CoCreateInstance(CLSID_FilterGraph) returns a Graph that answers IGraphBuilder, IMediaControl, IMediaEventEx,
// IVideoWindow and IMediaSeeking. The movie is decoded with FFmpeg (MPEG-1 video + MP2 audio) on a thread;
// the audio goes to an SDL audio stream and the video frames are drawn by MovieTick, which the message loop
// (PeekMessageA) calls: the GL context belongs to the main thread. At the end of the movie the graph queues
// EC_COMPLETE and sends the notify message, as DirectShow does (HandleMovieEvents then moves WinMain's state).
// Without FFmpeg (GTA_PORT_FFMPEG unset) no graph is made and the callers skip the movies.
#include "platform.h"

#include <control.h>
#include <string.h>

namespace port {
void (*MovieDrawHook)(const unsigned char* rgba, int w, int h) = nullptr;
}

#ifndef GTA_PORT_FFMPEG
namespace port {
bool MovieCreateGraph(REFCLSID, REFIID, void**) { return false; }
void MovieTick() {}
}  // namespace port
#else

#include <SDL3/SDL.h>

#include <atomic>
#include <deque>
#include <mutex>
#include <thread>
#include <vector>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/channel_layout.h>
#include <libavutil/imgutils.h>
#include <libswresample/swresample.h>
#include <libswscale/swscale.h>
}

namespace {

const GUID kClsidFilterGraph = {0xe436ebb3, 0x524f, 0x11ce, {0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
const GUID kIidUnknown = {0x00000000, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
const GUID kIidGraphBuilder = {0x56a868a9, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
const GUID kIidMediaControl = {0x56a868b1, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
const GUID kIidMediaEventEx = {0x56a868c0, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
const GUID kIidMediaSeeking = {0x36b73880, 0xc2c8, 0x11cf, {0x8b, 0x46, 0x00, 0x80, 0x5f, 0x6c, 0xef, 0x60}};
const GUID kIidVideoWindow = {0x56a868b4, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};

const HRESULT kNotFound = (HRESULT)0x80040216;  // VFW_E_NOT_FOUND
const HRESULT kNoEvent = (HRESULT)0x80004004;   // E_ABORT: GetEvent with an empty queue (DirectShow: VFW_E_TIMEOUT)

const int kAudioRate = 44100;
const size_t kMaxFrames = 8;       // decoded video frames waiting for their time
const int kMaxAudioAhead = kAudioRate * 4 * 1;  // bytes of audio queued ahead: 1 s of 16-bit stereo

struct Frame {
    double pts;
    std::vector<unsigned char> rgba;
};

struct Graph;
Graph* gActive = nullptr;  // the graph that is running (MovieTick draws it)

struct Graph : IGraphBuilder, IMediaControl, IMediaEventEx, IVideoWindow, IMediaSeeking {
    std::atomic<long> ref{1};

    // ---- the movie ----
    AVFormatContext* fmt = nullptr;
    AVCodecContext* vdec = nullptr;
    AVCodecContext* adec = nullptr;
    int vIndex = -1, aIndex = -1;
    SwsContext* sws = nullptr;
    SwrContext* swr = nullptr;
    SDL_AudioStream* audio = nullptr;
    int width = 0, height = 0;

    // ---- the player ----
    std::thread worker;
    std::atomic<bool> stopThread{false};
    std::mutex lock;  // frames, eof
    std::deque<Frame> frames;
    bool eof = false;
    double firstPts = -1;
    OAFilterState state = State_Stopped;
    Uint64 startNs = 0;      // SDL_GetTicksNS when the clock last started
    double playedSec = 0;    // clock time before that
    bool completed = false;
    std::deque<LONG> events;  // EC_* codes, for GetEvent
    OAHWND notifyWnd = 0;
    long notifyMsg = 0;

    ~Graph() { Close(); }

    // ---- IUnknown (one override answers for every base) ----
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        void* p = nullptr;
        if (IsEqualGUID(riid, kIidUnknown) || IsEqualGUID(riid, kIidGraphBuilder))
            p = static_cast<IGraphBuilder*>(this);
        else if (IsEqualGUID(riid, kIidMediaControl))
            p = static_cast<IMediaControl*>(this);
        else if (IsEqualGUID(riid, kIidMediaEventEx))
            p = static_cast<IMediaEventEx*>(this);
        else if (IsEqualGUID(riid, kIidVideoWindow))
            p = static_cast<IVideoWindow*>(this);
        else if (IsEqualGUID(riid, kIidMediaSeeking))
            p = static_cast<IMediaSeeking*>(this);
        if (out)
            *out = p;
        if (!p)
            return (HRESULT)0x80004002;  // E_NOINTERFACE
        ref++;
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return (ULONG)++ref; }
    ULONG STDMETHODCALLTYPE Release() override {
        long n = --ref;
        if (n == 0)
            delete this;
        return (ULONG)n;
    }

    // ---- IGraphBuilder ----
    HRESULT STDMETHODCALLTYPE RenderFile(LPCWSTR wfile, LPCWSTR) override {
        std::string name;
        for (const WCHAR* c = wfile; c && *c; c++)
            name += (char)*c;
        Close();
        if (avformat_open_input(&fmt, port::Path(name.c_str()).c_str(), nullptr, nullptr) < 0) {
            fmt = nullptr;
            return kNotFound;
        }
        if (avformat_find_stream_info(fmt, nullptr) < 0)
            return kNotFound;
        vIndex = av_find_best_stream(fmt, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);
        aIndex = av_find_best_stream(fmt, AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0);
        if (vIndex < 0)
            return kNotFound;
        vdec = OpenDecoder(vIndex);
        if (aIndex >= 0)
            adec = OpenDecoder(aIndex);
        if (!vdec)
            return kNotFound;
        width = vdec->width;
        height = vdec->height;
        return S_OK;
    }

    // ---- IMediaControl ----
    HRESULT STDMETHODCALLTYPE Run() override {
        if (!fmt)
            return kNotFound;
        if (state == State_Running)
            return S_OK;
        if (state == State_Stopped) {
            if (adec && !audio) {
                if (SDL_WasInit(SDL_INIT_AUDIO) || SDL_InitSubSystem(SDL_INIT_AUDIO)) {
                    SDL_AudioSpec spec = {SDL_AUDIO_S16, 2, kAudioRate};
                    audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
                }
            }
            stopThread = false;
            worker = std::thread([this] { Decode(); });
            playedSec = 0;
        }
        startNs = SDL_GetTicksNS();
        if (audio)
            SDL_ResumeAudioStreamDevice(audio);
        state = State_Running;
        gActive = this;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Pause() override {
        if (state == State_Running) {
            playedSec = Clock();
            if (audio)
                SDL_PauseAudioStreamDevice(audio);
            state = State_Paused;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Stop() override {
        StopPlayback();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetState(LONG, OAFilterState* s) override {
        if (s)
            *s = state;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE RenderFile(BSTR) override { return (HRESULT)0x80004001; }  // E_NOTIMPL

    // ---- IMediaEvent(Ex) ----
    HRESULT STDMETHODCALLTYPE GetEvent(LONG* code, LONG_PTR* p1, LONG_PTR* p2, LONG) override {
        if (events.empty())
            return kNoEvent;
        *code = events.front();
        events.pop_front();
        *p1 = *p2 = 0;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE WaitForCompletion(long, long*) override { return (HRESULT)0x80004001; }
    HRESULT STDMETHODCALLTYPE FreeEventParams(LONG, LONG_PTR, LONG_PTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetNotifyWindow(OAHWND wnd, long msg, LONG_PTR) override {
        notifyWnd = wnd;
        notifyMsg = msg;
        return S_OK;
    }

    // ---- IVideoWindow: the frame fills the game window, nothing to set ----
    HRESULT STDMETHODCALLTYPE put_Owner(OAHWND) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE put_WindowStyle(long) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE put_MessageDrain(OAHWND) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Visible(long) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetWindowPosition(long, long, long, long) override { return S_OK; }

    // ---- player ----
    double Clock() {
        return state == State_Running ? playedSec + (double)(SDL_GetTicksNS() - startNs) / 1e9 : playedSec;
    }

    AVCodecContext* OpenDecoder(int index) {
        AVStream* st = fmt->streams[index];
        const AVCodec* codec = avcodec_find_decoder(st->codecpar->codec_id);
        if (!codec)
            return nullptr;
        AVCodecContext* c = avcodec_alloc_context3(codec);
        avcodec_parameters_to_context(c, st->codecpar);
        if (avcodec_open2(c, codec, nullptr) < 0) {
            avcodec_free_context(&c);
            return nullptr;
        }
        return c;
    }

    void PushVideo(AVFrame* f) {
        sws = sws_getCachedContext(sws, f->width, f->height, (AVPixelFormat)f->format, f->width, f->height,
                                   AV_PIX_FMT_RGBA, SWS_BILINEAR, nullptr, nullptr, nullptr);
        Frame out;
        out.rgba.resize((size_t)f->width * f->height * 4);
        uint8_t* dst[1] = {out.rgba.data()};
        int stride[1] = {f->width * 4};
        sws_scale(sws, f->data, f->linesize, 0, f->height, dst, stride);
        double t = f->best_effort_timestamp == AV_NOPTS_VALUE
                       ? 0
                       : f->best_effort_timestamp * av_q2d(fmt->streams[vIndex]->time_base);
        for (;;) {  // wait for room
            {
                std::lock_guard<std::mutex> g(lock);
                if (frames.size() < kMaxFrames || stopThread)
                    break;
            }
            SDL_Delay(5);
        }
        std::lock_guard<std::mutex> g(lock);
        if (firstPts < 0)
            firstPts = t;
        out.pts = t - firstPts;
        frames.push_back(std::move(out));
    }

    void PushAudio(AVFrame* f) {
        if (!audio)
            return;
        if (!swr) {
            AVChannelLayout out;
            av_channel_layout_default(&out, 2);
            swr_alloc_set_opts2(&swr, &out, AV_SAMPLE_FMT_S16, kAudioRate, &f->ch_layout, (AVSampleFormat)f->format,
                                f->sample_rate, 0, nullptr);
            swr_init(swr);
        }
        int max = swr_get_out_samples(swr, f->nb_samples) + 64;
        std::vector<int16_t> buf((size_t)max * 2);
        uint8_t* dst[1] = {(uint8_t*)buf.data()};
        int n = swr_convert(swr, dst, max, (const uint8_t**)f->extended_data, f->nb_samples);
        if (n > 0) {
            while (!stopThread && SDL_GetAudioStreamQueued(audio) > kMaxAudioAhead)
                SDL_Delay(5);
            SDL_PutAudioStreamData(audio, buf.data(), n * 4);
        }
    }

    void Drain(AVCodecContext* c, bool video, AVFrame* f) {
        while (!stopThread && avcodec_receive_frame(c, f) == 0) {
            if (video)
                PushVideo(f);
            else
                PushAudio(f);
        }
    }

    void Decode() {
        AVPacket* pkt = av_packet_alloc();
        AVFrame* f = av_frame_alloc();
        while (!stopThread && av_read_frame(fmt, pkt) >= 0) {
            if (pkt->stream_index == vIndex && vdec) {
                avcodec_send_packet(vdec, pkt);
                Drain(vdec, true, f);
            } else if (pkt->stream_index == aIndex && adec) {
                avcodec_send_packet(adec, pkt);
                Drain(adec, false, f);
            }
            av_packet_unref(pkt);
        }
        if (!stopThread) {
            if (vdec) {
                avcodec_send_packet(vdec, nullptr);
                Drain(vdec, true, f);
            }
            if (adec) {
                avcodec_send_packet(adec, nullptr);
                Drain(adec, false, f);
            }
        }
        av_frame_free(&f);
        av_packet_free(&pkt);
        std::lock_guard<std::mutex> g(lock);
        eof = true;
    }

    void StopPlayback() {
        stopThread = true;
        if (worker.joinable())
            worker.join();
        if (audio) {
            SDL_DestroyAudioStream(audio);
            audio = nullptr;
        }
        if (gActive == this)
            gActive = nullptr;
        state = State_Stopped;
        playedSec = 0;
    }

    void Close() {
        StopPlayback();
        frames.clear();
        eof = false;
        completed = false;
        firstPts = -1;
        if (vdec)
            avcodec_free_context(&vdec);
        if (adec)
            avcodec_free_context(&adec);
        if (fmt)
            avformat_close_input(&fmt);
        if (sws) {
            sws_freeContext(sws);
            sws = nullptr;
        }
        if (swr)
            swr_free(&swr);
    }

    // The main thread: the newest frame that is due goes to the screen; the end of the movie is reported once.
    void Tick() {
        if (state != State_Running)
            return;
        double t = Clock();
        Frame due;
        bool have = false, finished = false;
        {
            std::lock_guard<std::mutex> g(lock);
            while (!frames.empty() && frames.front().pts <= t) {
                due = std::move(frames.front());
                frames.pop_front();
                have = true;
            }
            finished = eof && frames.empty() && (!audio || SDL_GetAudioStreamQueued(audio) <= 256); // a few bytes stay behind: less than the device wants
        }
        if (have && port::MovieDrawHook)
            port::MovieDrawHook(due.rgba.data(), width, height);
        else if (!finished)
            SDL_Delay(1);
        if (finished && !completed) {
            completed = true;
            events.push_back(EC_COMPLETE);
            if (notifyWnd)
                SendMessageA((HWND)(intptr_t)notifyWnd, (UINT)notifyMsg, 0, 0);
        }
    }
};

}  // namespace

namespace port {

bool MovieCreateGraph(REFCLSID clsid, REFIID iid, void** out) {
    if (!IsEqualGUID(clsid, kClsidFilterGraph))
        return false;
    Graph* g = new Graph;
    HRESULT hr = g->QueryInterface(iid, out);  // +1
    g->Release();                              // the creation reference
    return hr == S_OK;
}

void MovieTick() {
    if (gActive)
        gActive->Tick();
}

}  // namespace port

#endif  // GTA_PORT_FFMPEG
