// Boundary: unproven: Interior_c tile rectangle tests and writes (CheckTilesEmpty, SetTilesStatus). The original calls 0x5a6b10 from 0x5a70f0 and 0x5a6ba0 from 0x5a9920; it is a separate object from Interior.cpp (found by inlining trial).

#include "Common.h"
#include "Interior.h"

enum { INTERIOR_TILE_ROW_BYTES = 30 };

// 0x5a6b10
bool Interior_c::CheckTilesEmpty(int x, int y, int w, int h, char skipTab) {
    if (x >= 0 && y >= 0) {
        tEffectInterior* info = m_box;
        if (x + w <= (int)info->m_width && y + h <= (int)info->m_depth) {
            char* col = m_tiles + x * INTERIOR_TILE_ROW_BYTES + y;
            for (int i = 0; i < w; i++, col += INTERIOR_TILE_ROW_BYTES) {
                for (int j = 0; j < h; j++) {
                    if (col[j] != 0 && (skipTab == 0 || col[j] != 9)) return false;
                }
            }
            return true;
        }
    }
    return false;
}

// 0x5a6ba0
void Interior_c::SetTilesStatus(int x, int y, int w, int h, int v, char flag) {
    tEffectInterior* info = m_box;
    if (x < 0 || y < 0 || x + w > (int)info->m_width || y + h > (int)info->m_depth) return;
    char* col = m_tiles + x * INTERIOR_TILE_ROW_BYTES + y;
    for (int i = 0; i < w; i++, col += INTERIOR_TILE_ROW_BYTES) {
        for (int j = 0; j < h; j++) {
            char c = col[j];
            if (c == 9 && v == 5) col[j] = 10;
            else if (flag == 0) {
                if (c == 3) {
                    if (v == 3) return;
                    if (v == 4) col[j] = 4;
                } else if (c == 0) col[j] = (char)v;
            } else if (c != 5 && c != 7 && c != 8) col[j] = (char)v;
        }
    }
}
