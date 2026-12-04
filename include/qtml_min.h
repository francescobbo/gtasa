#pragma once
// Minimal QuickTime for Windows (QTML) declarations. The game links a static glue
// library: every API function is a stub (`mov eax, selector; jmp [dispatcher]`) at
// ~0x84c000-0x853000. All are cdecl (caller cleans the stack, QTML's `pascal` is empty on Win32).
//
// Names: CAEQTDecoder (0x4f2a20-0x4f321f) is Apple's "ConvertMovieSndTrack" sample code
// (GetMovieMedia / GetSoundDescriptionInfo / SoundConverterFillBufferDataProc) almost
// verbatim. The evidence: the four-character codes 'soun', 'wave' (siDecompressionParams),
// 'cvbr' (siClientAcceptsVBR) and 'NONE' (kSoundNotCompressed), the error codes -2009/-2008
// (invalidTrack/invalidMedia) and -231 (siUnknownInfoType), kExtendedSoundData (0x4000),
// extendedFlags 3/0xb, sizeof(ExtendedSoundComponentData) == 0x44, and the argument counts
// (SoundConverterFillBuffer 8, GetMediaSample 12, NewMovieFromFile 6). Names marked
// "inferred" rely on the call pattern only; QT_xxxxxx are not identified.

typedef short OSErr;
typedef unsigned char Boolean;
typedef unsigned long OSType;
typedef unsigned long UnsignedFixed;
typedef long TimeValue;
typedef long Size;
typedef char* Ptr;
typedef Ptr* Handle;
typedef unsigned char* BytePtr;

typedef struct MovieRecord* Movie;
typedef struct TrackRecord* Track;
typedef struct MediaRecord* Media;
typedef struct OpaqueSoundConverter* SoundConverter;

// QTML FSSpec: on Win32 the name is a Str255 (StrFileName), hence 0x108 bytes.
struct FSSpec {
    short vRefNum;           // +0x0
    long parID;              // +0x4
    unsigned char name[256]; // +0x8
};

struct SoundComponentData {   // 0x1c
    long flags;               // +0x00
    OSType format;            // +0x04
    short numChannels;        // +0x08
    short sampleSize;         // +0x0a
    UnsignedFixed sampleRate; // +0x0c
    long sampleCount;         // +0x10
    BytePtr buffer;           // +0x14
    long reserved;            // +0x18
};
typedef SoundComponentData* SoundComponentDataPtr;

struct ExtendedSoundComponentData { // 0x44
    SoundComponentData desc;        // +0x00
    long recordSize;                // +0x1c
    long extendedFlags;             // +0x20
    long bufferSize;                // +0x24
    long frameCount;                // +0x28
    long* frameSizesArray;          // +0x2c
    long commonFrameSize;           // +0x30
    void* extensionsPtr;            // +0x34
    long extensionsSize;            // +0x38
    unsigned long bufferFlags;      // +0x3c
    unsigned long bufferFlagsMask;  // +0x40
};

struct SoundDescription {
    long descSize;            // +0x00
    long dataFormat;          // +0x04
    long resvd1;              // +0x08
    short resvd2;             // +0x0c
    short dataRefIndex;       // +0x0e
    short version;            // +0x10
    short revlevel;           // +0x12
    long vendor;              // +0x14
    short numChannels;        // +0x18
    short sampleSize;         // +0x1a
    short compressionID;      // +0x1c
    short packetSize;         // +0x1e
    UnsignedFixed sampleRate; // +0x20
};
typedef SoundDescription** SoundDescriptionHandle;

typedef Boolean (*SoundConverterFillBufferDataUPP)(SoundComponentDataPtr* data, void* refCon);

enum {
    noErr = 0,
    siUnknownInfoType = -231,
    invalidMedia = -2008,
    invalidTrack = -2009,
    newMovieActive = 1,
    movieTrackMediaType = 1,
    fsRdPerm = 1,
    variableCompression = -2,
    kExtendedSoundData = 1 << 14,
    kExtendedSoundSampleCountNotValid = 1 << 0,
    kExtendedSoundBufferSizeValid = 1 << 1,
    kExtendedSoundCommonFrameSizeValid = 1 << 3,
};
#define SoundMediaType 'soun'
#define siDecompressionParams 'wave'
#define siClientAcceptsVBR 'cvbr'
#define kSoundNotCompressed 'NONE'

extern "C" {
// Memory Manager
Handle NewHandle(Size size);                               // 0x84d590
Size GetHandleSize(Handle h);                              // 0x84da90
void HLock(Handle h);                                      // 0x84d770
void HUnlock(Handle h);                                    // 0x84d790
void MoveHHi(Handle h);                                    // 0x84d9d0 inferred: called right before HLock (HLockHi)
void DisposeHandle(Handle h);                              // 0x84da50
Ptr NewPtr(Size size);                                     // 0x84d650
void DisposePtr(Ptr p);                                    // 0x84d9f0
OSErr MemError();                                          // 0x84d550
void BlockMoveData(const void* src, void* dst, Size size); // 0x84db70

// QTML / Movie Toolbox
OSErr InitializeQTML(long flags);                                           // 0x84dda0
void TerminateQTML();                                                       // 0x84df50
OSErr EnterMovies();                                                        // 0x84e000
void ExitMovies();                                                          // 0x84e020
OSErr GetMoviesError();                                                     // 0x84e040
OSErr NativePathNameToFSSpec(char* path, FSSpec* spec, long flags);         // 0x84d150 inferred: char* path -> FSSpec
OSErr QT_852280(FSSpec* spec, void* out16);                                 // 0x852280 unknown (FSpGetFInfo?), 16-byte out struct
OSErr OpenMovieFile(const FSSpec* file, short* resRefNum, char permission); // 0x84fe60
OSErr CloseMovieFile(short resRefNum);                                      // 0x84f1c0
OSErr NewMovieFromFile(Movie* m, short resRefNum, short* resId, unsigned char* resName,
                       short newMovieFlags, Boolean* dataRefWasChanged);           // 0x84f360
void DisposeMovie(Movie m);                                                        // 0x84e300
Track GetMovieIndTrackType(Movie m, long index, OSType trackType, long flags);     // 0x850440
Media GetTrackMedia(Track t);                                                      // 0x84e8c0
TimeValue GetMediaDuration(Media m);                                               // 0x84e960
void GetMediaSampleDescription(Media m, long index, SoundDescriptionHandle descH); // 0x84eae0
OSErr GetMediaSample(Media m, Handle dataOut, long maxSizeToGrow, long* size, TimeValue time,
                     TimeValue* sampleTime, TimeValue* durationPerSample,
                     SoundDescriptionHandle sampleDescriptionH, long* sampleDescriptionIndex,
                     long maxNumberOfSamples, long* numberOfSamples, short* sampleFlags);          // 0x84eba0
OSErr GetSoundDescriptionExtension(SoundDescriptionHandle desc, Handle* extension, OSType idType); // 0x850de0

// Sound Converter
OSErr SoundConverterOpen(const SoundComponentData* inputFormat, const SoundComponentData* outputFormat,
                         SoundConverter* sc);                                   // 0x84cc10
OSErr SoundConverterClose(SoundConverter sc);                                   // 0x84cc30
OSErr SoundConverterBeginConversion(SoundConverter sc);                         // 0x84cc70
OSErr SoundConverterSetInfo(SoundConverter sc, OSType selector, void* infoPtr); // 0x84ccf0
OSErr SoundConverterFillBuffer(SoundConverter sc, SoundConverterFillBufferDataUPP fillBufferDataUPP,
                               void* fillBufferDataRefCon, void* outputBuffer,
                               unsigned long outputBufferByteSize, unsigned long* bytesWritten,
                               unsigned long* framesWritten, unsigned long* outputFlags); // 0x84cd50
}
