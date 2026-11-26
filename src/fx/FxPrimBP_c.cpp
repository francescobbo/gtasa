// units.txt row 0x4b1330-0x4b13fe: FxPrimBP_c (RTTI), the prim blueprint base (include/Fx.h).
#include "Fx.h"

// 0x4b1330
FxPrimBP_c::FxPrimBP_c() {
    m_textures[0] = 0;
    m_textures[1] = 0;
    m_textures[2] = 0;
    m_textures[3] = 0;
}

int RwTextureDestroy(void* tex); // 0x828060
// 0x4b1360
FxPrimBP_c::~FxPrimBP_c() {
    if (m_textures[0]) {
        RwTextureDestroy(m_textures[0]);
        m_textures[0] = 0;
    }
    if (m_textures[1]) {
        RwTextureDestroy(m_textures[1]);
        m_textures[1] = 0;
    }
    if (m_textures[2]) {
        RwTextureDestroy(m_textures[2]);
        m_textures[2] = 0;
    }
    if (m_textures[2]) { // sic: the fourth texture is never destroyed
        RwTextureDestroy(m_textures[2]);
        m_textures[2] = 0;
    }
}
