#pragma once
// Minimal libvorbisfile declarations (game imports these from vorbisfile.dll via
// import-lib thunks, so plain extern "C" decls, not dllimport). Signatures follow
// libvorbis' vorbisfile.h; OggVorbis_File size 0x2d0 is what the game allocates.
#include <stddef.h>
typedef __int64 ogg_int64_t;

struct vorbis_info {
    int  version;  // +0x0
    int  channels; // +0x4
    long rate;     // +0x8
    // ...
};

struct OggVorbis_File { char opaque[0x2d0]; };

struct ov_callbacks {
    size_t (*read_func)(void* ptr, size_t size, size_t nmemb, void* datasource);
    int    (*seek_func)(void* datasource, ogg_int64_t offset, int whence);
    int    (*close_func)(void* datasource);
    long   (*tell_func)(void* datasource);
};

extern "C" {
int          ov_clear(OggVorbis_File* vf);
int          ov_open_callbacks(void* datasource, OggVorbis_File* vf, char* initial, long ibytes, ov_callbacks callbacks);
vorbis_info* ov_info(OggVorbis_File* vf, int link);
double       ov_time_total(OggVorbis_File* vf, int i);
double       ov_time_tell(OggVorbis_File* vf);
int          ov_time_seek_page(OggVorbis_File* vf, double pos);
long         ov_read(OggVorbis_File* vf, char* buffer, int length, int bigendianp, int word, int sgned, int* bitstream);
}
