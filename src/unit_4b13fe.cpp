// units.txt row 0x4b13fe-0x4b1530: FxPrimBP_c's matrix (include/Fx.h).
#include "Fx.h"

// the prim's 3x4 matrix from its 1/32767 shorts (identity when it has none)
// 0x4b1400
void FxPrimBP_c::GetRwMatrix(RwMatrix_fx* out) {
    float* m = (float*)out;
    if (!m_matrix) {
        m[0] = 1.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[4] = 0.0f;
        m[6] = 0.0f;
        m[8] = 0.0f;
        m[9] = 0.0f;
        m[12] = 0.0f;
        m[13] = 0.0f;
        m[14] = 0.0f;
        m[5] = 1.0f;
        m[10] = 1.0f;
        return;
    }
    float s = 32767.0f;
    m[0] = m_matrix[0] / s;
    m[1] = m_matrix[1] / s;
    m[2] = m_matrix[2] / s;
    m[4] = m_matrix[3] / s;
    m[5] = m_matrix[4] / s;
    m[6] = m_matrix[5] / s;
    m[8] = m_matrix[6] / s;
    m[9] = m_matrix[7] / s;
    m[10] = m_matrix[8] / s;
    m[12] = m_matrix[9] / s;
    m[13] = m_matrix[10] / s;
    m[14] = m_matrix[11] / s;
}
