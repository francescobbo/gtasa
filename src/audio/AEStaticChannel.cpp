// AEStaticChannel.cpp (name inferred from class), units.txt row 0x4fcb00-0x4fd1b1: CAEStaticChannel (RTTI).
#include <dsound.h>
#include <string.h>
#include "AEAudioChannel.h"

// 0x4fcb00
CAEStaticChannel::CAEStaticChannel(IDirectSound8* ds, short index, bool hw3d, int rate, unsigned short bits)
    : CAEAudioChannel(ds, index, rate, bits) {
    field_60 = 0;
    field_62 = 0;
    m_bHw3d = hw3d;
}

// buffer offsets beyond the header's fields (behavioural code; names by role)
#define SC_B(o) (*(unsigned char*)((char*)this + (o)))
#define SC_W(o) (*(unsigned short*)((char*)this + (o)))
#define SC_I(o) (*(unsigned*)((char*)this + (o)))
extern int gNumBuffers_bd6f58;          // 0xbd6f58 (DirectSound buffers alive)
extern unsigned gTimeInMs_4fc;           // 0xc0fd74
extern GUID gDs3dAlgorithm_8a29ec;      // 0x8a29ec
extern GUID gIID_IDirectSound3DBuffer_8a27ac; // 0x8a27ac
struct CAEFader_4fc { bool Func_4fa620(void* buffer, float volume, int step, int a3); }; // 0x4fa620
extern CAEFader_4fc gFader_4fc;          // 0xbd7f78

// 0x4fcb40
CAEStaticChannel::~CAEStaticChannel() {
    if (m_pBuffer)
        --gNumBuffers_bd6f58;
    if (m_pBuffer)
        m_pBuffer->Release();
    m_pBuffer = 0;
    if (field_c)
        field_c->Release();
    field_c = 0;
}

// starts at the sample position a0 (when there is no loop), paused when a2 is 0
// 0x4fcbd0
void CAEStaticChannel::Play(int a0, int a1, float a2) {
    if ((!field_44 || !SC_I(0x64)) && (short)a0) {
        m_pBuffer->SetCurrentPosition(Func_4e1c60((short)a0));
        SC_B(0x61) = 1;
    } else
        SC_B(0x61) = 0;
    field_62 = 1;
    field_38 = a2 == 0.0f;
}

// 0x4fcc40
bool CAEStaticChannel::Func_4fcc40(void* data, unsigned size, short a3, short a4, short loopStart, unsigned short rate) {
    if (!data || !rate)
        return false;
    if (m_pBuffer)
        gNumBuffers_bd6f58--;
    if (m_pBuffer)
        m_pBuffer->Release();
    m_pBuffer = 0;
    if (field_c)
        field_c->Release();
    SC_I(0x84) = (unsigned)data;
    SC_W(0x8c) = a4;
    field_c = 0;
    SC_I(0x64) = 0;
    SC_I(0x68) = 0;
    field_44 = 0;
    field_60 = 0;
    field_38 = 0;
    SC_I(0x6c) = 0;
    SC_I(0x2c) = size;
    SC_W(0x88) = a3;
    if (loopStart != -1) {
        field_44 = 1;
        SC_I(0x64) = ((int)loopStart << 4) >> 3;
        SC_I(0x68) = size;
    }
    unsigned bufBytes;
    if (!field_44 || !SC_I(0x64)) {
        bufBytes = size;
        SC_I(0x24) = size;
    } else {
        unsigned total = SC_I(0x68);
        unsigned seg = total - SC_I(0x64);
        SC_I(0x7c) = seg;
        if (total < 24000)
            total = 24000;
        unsigned reps = total / seg + 1;
        SC_I(0x6c) = reps;
        bufBytes = reps * seg;
        SC_I(0x24) = bufBytes;
    }
    DSBUFFERDESC desc;
    desc.dwSize = 0x24;
    desc.dwFlags = (m_bHw3d == 0) * 4 + 0x80b4;
    desc.dwBufferBytes = bufBytes;
    desc.dwReserved = 0;
    desc.lpwfxFormat = &m_format;
    desc.guid3DAlgorithm = gDs3dAlgorithm_8a29ec;
    m_format.cbSize = 0;
    m_format.nChannels = 1;
    m_format.wBitsPerSample = 16;
    m_format.nAvgBytesPerSec = rate * 2;
    m_format.nBlockAlign = 2;
    m_format.nSamplesPerSec = rate;
    m_format.wFormatTag = WAVE_FORMAT_PCM;
    m_nFrequency = rate;
    m_nBufferFrequency = rate;
    if (((IDirectSound*)m_pDirectSound)->CreateSoundBuffer(&desc, &m_pBuffer, 0) < 0)
        return false;
    gNumBuffers_bd6f58++;
    void* p;
    DWORD len;
    if (m_pBuffer->Lock(0, SC_I(0x2c), &p, &len, 0, 0, DSBLOCK_ENTIREBUFFER) < 0) {
        if (m_pBuffer)
            m_pBuffer->Release();
        m_pBuffer = 0;
        return false;
    }
    int start = 0;
    unsigned loop = SC_I(0x64);
    if (!loop) {
        memcpy(p, (void*)SC_I(0x84), size);
        if (size < SC_I(0x2c))
            memset((char*)p + size, 0, SC_I(0x2c) - size);
        field_60 = 0;
    } else {
        start = SC_I(0x24) - loop;
        memcpy((char*)p + start, (void*)SC_I(0x84), loop);
        unsigned short n = (unsigned short)(SC_I(0x64) / SC_I(0x7c)) + 1;
        SC_W(0x80) = n;
        SC_I(0x78) = SC_I(0x24) - n * SC_I(0x7c);
        if (SC_I(0x6c) != n) {
            unsigned i = 0;
            do {
                memcpy((char*)p + i * SC_I(0x7c), (char*)SC_I(0x84) + SC_I(0x64), SC_I(0x7c));
                i = (i + 1) & 0xffff;
            } while (i < SC_I(0x6c) - SC_W(0x80));
        }
        SC_I(0x74) = (short)Func_4e1c40(SC_I(0x64));
        field_60 = 1;
    }
    m_pBuffer->Unlock(p, len, 0, 0);
    m_pBuffer->SetCurrentPosition(start);
    m_pBuffer->QueryInterface(gIID_IDirectSound3DBuffer_8a27ac, (void**)&field_c);
    m_fVolume = -100.0f;
    m_pBuffer->SetVolume(-10000);
    return true;
}

// starts the buffer (faded in from -100 dB when it was positioned by Play)
// 0x4fcf50
void CAEStaticChannel::Vfunc6() {
    IDirectSoundBuffer* b = m_pBuffer;
    if (b && field_62 && !field_38) {
        if (SC_B(0x61)) {
            b->SetVolume(-10000);
            if (!gFader_4fc.Func_4fa620(m_pBuffer, m_fVolume, -2, 0))
                m_pBuffer->SetVolume((LONG)(m_fVolume * 100.0));
        }
        m_pBuffer->Play(0, 0, field_44 != 0);
        SC_I(0x70) = gTimeInMs_4fc;
        field_62 = 0;
    }
}

// after the intro has played, its part of the buffer becomes loop copies; a finished buffer is freed
// 0x4fcfe0
void CAEStaticChannel::Service() {
    IDirectSoundBuffer* b = m_pBuffer;
    if (!b) {
        m_nBufferStatus = 0;
        return;
    }
    if (field_60 && SC_I(0x74) < (unsigned)(gTimeInMs_4fc - SC_I(0x70))) {
        void* p;
        DWORD len;
        b->Lock(SC_I(0x78), SC_I(0x7c), &p, &len, 0, 0, 0);
        for (int i = 0; i < SC_W(0x80); i++)
            memcpy((char*)p + SC_I(0x7c) * i, (char*)SC_I(0x84) + SC_I(0x64), SC_I(0x7c));
        m_pBuffer->Unlock(p, len, 0, 0);
        field_60 = 0;
    }
    UpdateStatus();
    if (!field_38 && !(m_nBufferStatus & DSBSTATUS_PLAYING)) {
        if (m_pBuffer)
            gNumBuffers_bd6f58--;
        if (m_pBuffer)
            m_pBuffer->Release();
        m_pBuffer = 0;
    }
}


// playing, or paused / about to start
// 0x4fd0c0
bool CAEStaticChannel::Vfunc2() {
    if (!m_pBuffer)
        return false;
    if (!field_38 && !field_62)
        return m_nBufferStatus & DSBSTATUS_PLAYING;
    return true;
}

// ms played (-1 when not playing)
// 0x4fd0e0
int CAEStaticChannel::GetPlayTime() {
    if (!Vfunc2())
        return -1;
    return (short)Func_4e1c40(GetCurrentPosition());
}

// 0x4fd110
int CAEStaticChannel::GetLength() { return (short)Func_4e1c40(SC_I(0x2c)); }

// fades out and frees the buffer
// 0x4fd120
void CAEStaticChannel::Stop() {
    if (m_pBuffer && (m_nBufferStatus & DSBSTATUS_PLAYING)) {
        if (!gFader_4fc.Func_4fa620(m_pBuffer, -100.0f, -1, 1))
            m_pBuffer->Stop();
    }
    if (m_pBuffer)
        gNumBuffers_bd6f58--;
    if (m_pBuffer)
        m_pBuffer->Release();
    m_pBuffer = 0;
    if (field_c)
        field_c->Release();
    field_38 = 0;
    field_c = 0;
}

// 0x4fd190 target: ??_GCAEStaticChannel@@UAEPAXI@Z
