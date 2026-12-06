#pragma once

struct CColSurface {
    unsigned char m_nMaterial; // +0x0
    unsigned char m_nPiece;    // +0x1
    unsigned char m_nLighting; // +0x2
    unsigned char m_nLight;    // +0x3
};
typedef char CColSurface_size_check[sizeof(CColSurface) == 4 || sizeof(void*) != 4 ? 1 : -1];
