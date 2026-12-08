#pragma once
// The port's stand-in for include/vorbisfile_min.h (the compat folder comes first on the include path): the real
// libvorbisfile declarations. The game allocates sizeof(OggVorbis_File); the 32-bit size of the original
// header (0x2d0) is too small for the 64-bit library, which then writes past the block, over its own callbacks.
#include <vorbis/vorbisfile.h>
