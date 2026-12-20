// units.txt row 0x4b1330-0x4b1530: FxPrimBP_c (RTTI), the prim blueprint base (include/Fx.h).
// GetRwMatrix (0x4b1400) came from the fragment Fx/FxPrimBP_c.cpp (one function, same class: merged here).
#include "Fx.h"

int RwTextureDestroy(void* tex); // 0x828060

// 0x4b1330
FxPrimBP_c::FxPrimBP_c() {
    m_textures[0] = 0;
    m_textures[1] = 0;
    m_textures[2] = 0;
    m_textures[3] = 0;
}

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

// the prim's 3x4 matrix from its 1/32767 shorts (identity when it has none)
// 0x4b1400
void FxPrimBP_c::GetRwMatrix(RwMatrix_fx* out) {
    // the float index of each entry: m[0..2] right, m[4..6] up, m[8..10] at, m[12..14] pos (m[3], m[7], m[11] are the flags/pad words)
    if (!m_matrix) {
        out->right.x = 1.0f;
        out->right.y = 0.0f;
        out->right.z = 0.0f;
        out->up.x = 0.0f;
        out->up.z = 0.0f;
        out->at.x = 0.0f;
        out->at.y = 0.0f;
        out->pos.x = 0.0f;
        out->pos.y = 0.0f;
        out->pos.z = 0.0f;
        out->up.y = 1.0f;
        out->at.z = 1.0f;
        return;
    }
    float s = 32767.0f;
    out->right.x = m_matrix[0] / s;
    out->right.y = m_matrix[1] / s;
    out->right.z = m_matrix[2] / s;
    out->up.x = m_matrix[3] / s;
    out->up.y = m_matrix[4] / s;
    out->up.z = m_matrix[5] / s;
    out->at.x = m_matrix[6] / s;
    out->at.y = m_matrix[7] / s;
    out->at.z = m_matrix[8] / s;
    out->pos.x = m_matrix[9] / s;
    out->pos.y = m_matrix[10] / s;
    out->pos.z = m_matrix[11] / s;
}
