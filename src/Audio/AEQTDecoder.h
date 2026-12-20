#pragma once
// RTTI: CAEQTDecoder (base CAEStreamingDecoder). Layout from the matched code in src/Audio/AEQTDecoder.cpp;
// size 0xc4 from the operator new in the user-track/stream openers (0x4ffa40, 0x4fe820).
#include "AEStreamingDecoder.h"
#include "qtml_min.h"

// The sample's SCFillBufferData (refCon of the fill callback).
struct SCFillBufferData {                // 0x5c
    ExtendedSoundComponentData compData; // +0x00
    Handle hSource;                      // +0x44
    Media sourceMedia;                   // +0x48
    TimeValue getMediaAtThisTime;        // +0x4c
    TimeValue sourceDuration;            // +0x50
    unsigned int maxBufferSize;          // +0x54
    Boolean isThereMoreSource;           // +0x58
    Boolean isSourceVBR;                 // +0x59
};

// Output of GetSoundDescriptionInfo (0x40 bytes; only the fields it writes are known).
struct tQTSoundFormat {
    int field_0;
    int numChannels;          // +0x04
    UnsignedFixed sampleRate; // +0x08
    char pad0c[0x28 - 0x0c];
    OSType format; // +0x28
    char pad2c[0x38 - 0x2c];
    short compressionID; // +0x38
    char pad3a[0x3e - 0x3a];
    short sampleSize; // +0x3e
    char pad40[0x44 - 0x40];
};

class CAEQTDecoder : public CAEStreamingDecoder {
public:
    CAEQTDecoder(char* fileName, int streamId);
    bool Initialise();
    unsigned FillBuffer(void* buf, unsigned size);
    int GetStreamLengthMs();
    int GetStreamPlayTimeMs();
    void SetCursor(unsigned ms);
    int GetSampleRate();
    ~CAEQTDecoder();
    int GetStreamID();

    static void Shutdown(); // placeholder name: ExitMovies + TerminateQTML
    static bool Startup();  // placeholder name: InitQT() == noErr

    char* m_fileName;                                // +0x08 file name, owned
    bool m_bInitialised;                             // +0x0c initialised
    Movie m_movie;                                   // +0x10
    Media m_media;                                   // +0x14
    SoundConverter m_converter;                      // +0x18
    SoundComponentData m_inputFormat;                // +0x1c
    SoundComponentData m_outputFormat;               // +0x38
    SCFillBufferData m_fillData;                     // +0x54
    SoundConverterFillBufferDataUPP m_fillBufferUPP; // +0xb0
    int m_streamId;                                  // +0xb4 stream id (ctor arg)
    int m_lengthMs;                                  // +0xb8 length in ms
    int m_sampleRate;                                // +0xbc sample rate (44100)
    float m_timeUnitsPerMs;                          // +0xc0 media time units per ms (44.1)
};

static_assert(sizeof(CAEQTDecoder) == 0xc4 || sizeof(void*) != 4, "CAEQTDecoder size");

// declared for the units that call them (tools/declhome.py --move)
OSErr GetMovieMedia(char* fileName, Movie* outMovie, Media* outMedia);
OSErr GetSoundDescriptionInfo(Media inMedia, Ptr* outDecompressionParams, tQTSoundFormat* outFormat);
OSErr InitQT();
Boolean SoundConverterFillBufferDataProc(SoundComponentDataPtr* outData, void* inRefCon);
