#pragma once

struct CColTriangle {
    unsigned short m_vertices[3]; // +0x0
    unsigned char m_nMaterial;    // +0x6
    unsigned char m_nLighting;    // +0x7
};
typedef char CColTriangle_size_check[sizeof(CColTriangle) == 8 || sizeof(void*) != 4 ? 1 : -1];
