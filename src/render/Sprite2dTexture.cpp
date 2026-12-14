// Boundary: unproven: objmap low confidence (sprite object 0x753ae0-0x756aa0). The CSprite2d methods of that run;
// the screen sprite and batch functions are in SpriteDraw.cpp.
#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include "RwD3D9Raster.h"
#include <stdio.h>
#include <math.h>
#include "Im2DVertex.h"
#include "RGBA.h"
#include "RwGlobals.h"
#include "Camera.h"
#include "Im3DVertex.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "Sprite2d.h"
#include "rw_api.h"
#include "SpriteDraw.h"
// Boundary: unproven: objmap low confidence (sprite object 0x753ae0-0x756aa0). The CSprite2d methods of the
// same run; the sprite draw functions are in SpriteDraw.cpp.

// 0x756980
void CSprite2d::DeleteTexture() {
    if (m_pTexture) {
        RwTextureDestroy((RwTexture *)m_pTexture);
        m_pTexture = 0;
    }
}

// name: Android CSprite2d::SetRecipNearClip, empty, FrontendIdle order
// 0x7569a0
void SetRecipNearClip() {}

// Sprite texture by name (no mask), destroying the previous one.
// name: Android CSprite2d::SetTexture(name)
// 0x7569b0
void CSprite2d::SetTexture(const char* name) {
    if (m_pTexture) {
        RwTextureDestroy((RwTexture *)m_pTexture);
        m_pTexture = 0;
    }
    if (name)
        m_pTexture = RwTextureRead(name, 0);
}

// Sprite m_pTexture by name and mask from the current texture dictionary (both needed).
// name: Android CSprite2d::SetTexture(name, mask)
// 0x7569f0
void CSprite2d::SetTextureWithMask(const char* name, const char* mask) {
    if (name && mask)
        m_pTexture = RwTextureRead(name, mask);
}

// separate u (bits 8..11) and v (bits 12..15) addressing modes in the RwTexture word at +0x50
// 0x756a20
void* CSprite2d::SetAddressingUV(int u, int v) {
    if (m_pTexture) {
        ((RwTexture*)m_pTexture)->filterAddressing =
            (((RwTexture*)m_pTexture)->filterAddressing & 0xfffff0ff) | (((unsigned)u << 8) & 0xf00);
        RwTexture* tex = (RwTexture*)m_pTexture;
        tex->filterAddressing = (tex->filterAddressing & 0xffff0fff) | (((unsigned)v << 12) & 0xf000);
        return tex;
    }
    return 0;
}

// texture address mode (u and v) in bits 8..15 of the RwTexture's filter/addressing word (+0x50)
// 0x756a60
void* CSprite2d::SetAddressing(int mode) {
    if (m_pTexture) {
        unsigned m = mode & 0xf;
        ((RwTexture*)m_pTexture)->filterAddressing =
            (((m << 4) | m) << 8) | (((RwTexture*)m_pTexture)->filterAddressing & 0xffff00ff);
        return m_pTexture;
    }
    return 0;
}
