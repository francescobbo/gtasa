// Name inferred from the 16-byte XOR key and its use by CAEDataStream.
#include "StreamXorTransform.h"

// Key = a fixed 16-byte table, byte i XORed with i.
// 0x4fec30
void CStreamXorTransform::InitKey() {
    unsigned char key[16] = {0xea, 0x3b, 0xc6, 0xa2, 0x9e, 0xad, 0x12, 0xf4,
                             0x40, 0xb9, 0xdd, 0x28, 0x91, 0xe5, 0xf1, 0xfe};
    for (int i = 0; i < 16; i++)
        m_key[i] = key[i] ^ i;
}

// buf[i] ^= key[(pos + i) % 16].
// 0x4fec80
void CStreamXorTransform::Apply(void* buf, unsigned size, unsigned pos) {
    unsigned char* p = (unsigned char*)buf;
    for (unsigned i = 0; i < size; i++)
        p[i] ^= m_key[(pos + i) % 16];
}
