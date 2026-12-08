// GTA_PORT side of include/RwStream.h: RwStream wraps a librw stream (file, memory, or the port's custom-callback
// stream); RwStreamOpen / Read / Skip / Close are the port shim's (phase 4 step 3).
#pragma once
#include "rwport_base.h"

struct RwStream {
    int type;          // RwStreamType: 1 file, 2 file name, 3 memory, 4 custom (RW SDK values)
    int accessType;    // RwStreamAccessType
    rw::Stream* impl;  // the librw stream that does the work
    int rwOwned;
    // memory streams: the read position (txd reader saves and restores it)
    unsigned _get_memoryPosition() const { return impl->tell(); }
    void _put_memoryPosition(unsigned p) { impl->seek((int32_t)p, 0); }
    __declspec(property(get = _get_memoryPosition, put = _put_memoryPosition)) unsigned memoryPosition;
};
