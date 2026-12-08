// Boundary: unproven: GXT table loaders, CKeyArray::Load (TKEY chunk) and CData::Load (TDAT chunk). The original calls 0x6cce50 and 0x6ccf90 from 0x6cdba0 (CText::Load); they are a separate object from Text.cpp (found by inlining trial).

#include <stdio.h>
#include <new>
#include "Text.h"

int FileRead(FILE* f, void* buf, int size); // 0x5488f0

// 0x6cce50
bool CKeyArray::Load(unsigned size, FILE* f, int* offset, int skipRead) {
    m_size = size / 8;
    unsigned char* bytes = new unsigned char[(size / 8) * PORT_KEY_BYTES];
    m_data = (Key*)bytes;
    for (unsigned i = 0; i < size; i++) {
        unsigned char b;
        int r = skipRead;
        if (!skipRead)
            r = FileRead(f, &b, 1);
        if (r != 1)
            return false;
        bytes[i] = b;
        (*offset)++;
    }
#ifdef GTA_PORT
    PortWidenKeys(m_data, m_size);
#endif
    return true;
}

// 0x6ccf90
bool CData::Load(unsigned size, FILE* f, int* offset, int skipRead) {
    m_size = size;
    m_data = new char[size];
    for (unsigned i = 0; i < size; i++) {
        unsigned char b;
        int r = skipRead;
        if (!skipRead)
            r = FileRead(f, &b, 1);
        if (r != 1)
            return false;
        m_data[i] = b;
        (*offset)++;
    }
    return true;
}
