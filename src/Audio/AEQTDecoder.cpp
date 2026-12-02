// AEQTDecoder.cpp (name inferred from class), 0x4f2a20-0x4f321f: CAEQTDecoder (RTTI .?AVCAEQTDecoder@@, vtable 0x8a900c).
// Decodes User Tracks through QuickTime. The QuickTime part is Apple's "ConvertMovieSndTrack"
// sample (GetMovieMedia, GetSoundDescriptionInfo, SoundConverterFillBufferDataProc, SCFillBufferData),
// see qtml_min.h for the evidence. Data: float 44.1 at 0x8a9038 and double (double)44.1f at 0x8a9030.
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"
#include "qtml_min.h"
#include <stddef.h>
#include "AEQTDecoder.h"

static bool s_bQTInitialised; // 0xbf1368

OSErr InitQT();
OSErr GetMovieMedia(char* fileName, Movie* outMovie, Media* outMedia);
OSErr GetSoundDescriptionInfo(Media inMedia, Ptr* outDecompressionParams, tQTSoundFormat* outFormat);
Boolean SoundConverterFillBufferDataProc(SoundComponentDataPtr* outData, void* inRefCon);

// 0x4f2a20
CAEQTDecoder::CAEQTDecoder(char* fileName, int streamId) : CAEStreamingDecoder(NULL) {
    m_fileName = fileName;
    m_bInitialised = false;
    m_movie = NULL;
    m_media = NULL;
    m_streamId = streamId;
}

// Two inline functions of other classes, emitted in this unit (bodies in their headers). Both are Steam-only:
// CAEDataStream is 0x2c here (gta-reversed's 1.0 one is 0x28) with an extra field at +0x24, and
// CAEStreamingDecoder has a 9th virtual slot returning the cached track header; both are Steam additions.
// 0x4f2a60 target: ?GetTrackHeader@CAEDataStream@@QAEPAXXZ

// 0x4f2a70 target: ?GetTrackHeader@CAEStreamingDecoder@@UAEPAXXZ

// 0x4f2a80
int CAEQTDecoder::GetStreamID() { return m_streamId; }

// 0x4f2a90
CAEQTDecoder::~CAEQTDecoder() {
    if (m_fileName)
        delete m_fileName;
    if (m_bInitialised) {
        DisposeMovie(m_movie);
        DisposeHandle(m_fillData.hSource);
        SoundConverterClose(m_converter);
    }
}

// 0x4f2b10
void CAEQTDecoder::Shutdown() {
    ExitMovies();
    TerminateQTML();
}

// 0x4f2b20
unsigned CAEQTDecoder::FillBuffer(void* buf, unsigned size) {
    unsigned long bytesWritten = 0, framesWritten = 0, outputFlags = 0;
    if (!m_bInitialised)
        return -1;
    SoundConverterFillBuffer(m_converter, m_fillBufferUPP, &m_fillData, buf, size, &bytesWritten, &framesWritten, &outputFlags);
    return bytesWritten;
}

// 0x4f2b80
int CAEQTDecoder::GetSampleRate() {
    if (!m_bInitialised)
        return -1;
    return m_sampleRate;
}

// 0x4f2ba0
void CAEQTDecoder::SetCursor(unsigned ms) {
    if (m_bInitialised)
        m_fillData.getMediaAtThisTime = (TimeValue)(m_timeUnitsPerMs * (float)ms);
}

// 0x4f2be0
int CAEQTDecoder::GetStreamLengthMs() {
    if (m_bInitialised)
        return m_lengthMs;
    return -1;
}

// 0x4f2c00
int CAEQTDecoder::GetStreamPlayTimeMs() {
    if (m_bInitialised)
        return (int)(m_fillData.getMediaAtThisTime / m_timeUnitsPerMs);
    return -1;
}

// 0x4f2c20
OSErr InitQT() {
    if (!s_bQTInitialised) {
        OSErr err = InitializeQTML(0);
        if (err)
            return err;
        err = EnterMovies();
        if (err)
            return err;
    }
    s_bQTInitialised = true;
    return noErr;
}

// 0x4f2c60
OSErr GetMovieMedia(char* fileName, Movie* outMovie, Media* outMedia) {
    FSSpec spec;
    char info[16];
    short refNum;
    short resID;
    Boolean wasChanged;
    Movie movie = NULL;
    NativePathNameToFSSpec(fileName, &spec, 0);
    OSErr err = QT_852280(&spec, info);
    if (err)
        return err;
    resID = 0;
    err = OpenMovieFile(&spec, &refNum, fsRdPerm);
    if (err)
        return err;
    err = NewMovieFromFile(&movie, refNum, &resID, NULL, newMovieActive, &wasChanged);
    CloseMovieFile(refNum);
    if (err == noErr) {
        Track track = GetMovieIndTrackType(movie, 1, SoundMediaType, movieTrackMediaType);
        if (!track)
            return invalidTrack;
        *outMedia = GetTrackMedia(track);
        if (!*outMedia)
            err = invalidMedia;
        *outMovie = movie;
    }
    return err;
}

// 0x4f2d40
OSErr GetSoundDescriptionInfo(Media inMedia, Ptr* outDecompressionParams, tQTSoundFormat* outFormat) {
    Handle ext;
    SoundDescriptionHandle hDesc = (SoundDescriptionHandle)NewHandle(0);
    GetMediaSampleDescription(inMedia, 1, hDesc);
    OSErr err = GetMoviesError();
    if (err == noErr) {
        ext = NewHandle(0);
        err = GetSoundDescriptionExtension(hDesc, &ext, siDecompressionParams);
        if (noErr == err) {
            Size size = GetHandleSize(ext);
            HLock(ext);
            *outDecompressionParams = NewPtr(size);
            err = MemError();
            BlockMoveData(*ext, *outDecompressionParams, size);
            HUnlock(ext);
        } else {
            err = noErr;
        }
        outFormat->format = (*hDesc)->dataFormat;
        outFormat->numChannels = (*hDesc)->numChannels;
        outFormat->sampleSize = (*hDesc)->sampleSize;
        outFormat->sampleRate = (*hDesc)->sampleRate;
        outFormat->compressionID = (*hDesc)->compressionID;
    }
    if (ext)
        DisposeHandle(ext);
    if (hDesc)
        DisposeHandle((Handle)hDesc);
    return err;
}

// 0x4f2e40
Boolean SoundConverterFillBufferDataProc(SoundComponentDataPtr* outData, void* inRefCon) {
    SCFillBufferData* pFillData = (SCFillBufferData*)inRefCon;
    if (pFillData->getMediaAtThisTime >= pFillData->sourceDuration) {
        pFillData->isThereMoreSource = false;
        pFillData->compData.desc.buffer = NULL;
        pFillData->compData.desc.sampleCount = 0;
        pFillData->compData.bufferSize = 0;
        pFillData->compData.commonFrameSize = 0;
    }
    if (pFillData->isThereMoreSource) {
        long sourceBytesReturned;
        long numberOfSamples;
        TimeValue sourceReturnedTime, durationPerSample;
        OSErr err = GetMediaSample(pFillData->sourceMedia, pFillData->hSource, pFillData->maxBufferSize,
                                   &sourceBytesReturned, pFillData->getMediaAtThisTime, &sourceReturnedTime,
                                   &durationPerSample, NULL, NULL, 0, &numberOfSamples, NULL);
        if (noErr != err || sourceBytesReturned == 0) {
            pFillData->isThereMoreSource = false;
            pFillData->compData.desc.buffer = NULL;
            pFillData->compData.desc.sampleCount = 0;
            pFillData->compData.bufferSize = 0;
            pFillData->compData.commonFrameSize = 0;
        }
        pFillData->getMediaAtThisTime = sourceReturnedTime + durationPerSample * numberOfSamples;
        pFillData->compData.desc.sampleCount = durationPerSample * numberOfSamples;
        pFillData->compData.bufferSize = sourceBytesReturned;
        if (pFillData->isSourceVBR)
            pFillData->compData.commonFrameSize = sourceBytesReturned / numberOfSamples;
    }
    *outData = &pFillData->compData.desc;
    return pFillData->isThereMoreSource;
}

// 0x4f2f10 target: ??_GCAEQTDecoder@@UAEPAXI@Z

// 0x4f2fb0
bool CAEQTDecoder::Startup() { return InitQT() == noErr; }

// 0x4f2ff0
bool CAEQTDecoder::Initialise() {
    Ptr decompressionParams = NULL;
    tQTSoundFormat format;
    if (GetMovieMedia(m_fileName, &m_movie, &m_media))
        return false;
    if (GetSoundDescriptionInfo(m_media, &decompressionParams, &format))
        return false;

    m_inputFormat.flags = 0;
    m_inputFormat.format = format.format;
    m_inputFormat.numChannels = (short)format.numChannels;
    m_inputFormat.sampleSize = format.sampleSize;
    m_inputFormat.sampleRate = format.sampleRate;
    m_inputFormat.sampleCount = 0;
    m_inputFormat.buffer = NULL;
    m_inputFormat.reserved = 0;

    m_outputFormat.flags = 0;
    m_outputFormat.format = kSoundNotCompressed;
    m_outputFormat.numChannels = 2;
    m_outputFormat.sampleSize = 16;
    m_outputFormat.sampleRate = 44100 << 16;
    m_outputFormat.sampleCount = 0;
    m_outputFormat.buffer = NULL;
    m_outputFormat.reserved = 0;

    m_fillData.isSourceVBR = format.compressionID == variableCompression;

    if (SoundConverterOpen(&m_inputFormat, &m_outputFormat, &m_converter))
        return false;
    SoundConverterSetInfo(m_converter, siClientAcceptsVBR, (void*)1);
    OSErr err = SoundConverterSetInfo(m_converter, siDecompressionParams, decompressionParams);
    if (decompressionParams)
        DisposePtr(decompressionParams);
    if (siUnknownInfoType == err)
        err = noErr;
    if (err)
        return false;
    if (SoundConverterBeginConversion(m_converter))
        return false;

    m_fillData.sourceMedia = m_media;
    m_fillData.getMediaAtThisTime = 0;
    m_fillData.sourceDuration = GetMediaDuration(m_media);
    m_fillData.isThereMoreSource = true;
    m_fillData.maxBufferSize = 0x10000;
    m_fillData.hSource = NewHandle(m_fillData.maxBufferSize);
    if (MemError())
        return false;
    MoveHHi(m_fillData.hSource);
    HLock(m_fillData.hSource);

    m_fillData.compData.desc = m_inputFormat;
    m_fillData.compData.desc.buffer = (BytePtr)*m_fillData.hSource;
    m_fillData.compData.desc.flags = kExtendedSoundData;
    m_fillData.compData.recordSize = sizeof(ExtendedSoundComponentData);
    m_fillData.compData.extendedFlags = kExtendedSoundSampleCountNotValid | kExtendedSoundBufferSizeValid;
    if (m_fillData.isSourceVBR)
        m_fillData.compData.extendedFlags |= kExtendedSoundCommonFrameSizeValid;
    m_fillData.compData.bufferSize = 0;

    m_timeUnitsPerMs = 44.1f;
    m_fillBufferUPP = SoundConverterFillBufferDataProc;
    m_sampleRate = 44100;
    m_lengthMs = (int)(m_fillData.sourceDuration / (double)m_timeUnitsPerMs);
    m_bInitialised = true;
    if (GetStreamLengthMs() < 7000)
        m_bInitialised = false;
    return m_bInitialised;
}
