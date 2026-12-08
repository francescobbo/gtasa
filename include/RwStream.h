#pragma once
// RenderWare 3.6 RwStream (rwstream.h): type, access type, position, a union of the memory / file / custom
// stream, then rwOwned. Only the memory-stream view the txd reader uses is named (position at +0xc);
// the union is padded to its largest member (custom: 4 callbacks + data pointer).
#ifdef GTA_PORT
#include "../port/posix/rw/port_RwStream.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RwStream {
    int type;               // +0x0 RwStreamType
    int accessType;         // +0x4 RwStreamAccessType
    int position;           // +0x8
    unsigned memoryPosition; // +0xc union Type: memory.position
    char field_10[0x10];    // +0x10 memory.nSize / memBlock, rest of the union
    int rwOwned;            // +0x20
};
typedef char RwStream_size_check[sizeof(RwStream) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
#endif
