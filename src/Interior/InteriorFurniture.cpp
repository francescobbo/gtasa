// Interior furniture placement helper; name inferred from behaviour.
// Separate from its callers: the original calls 0x5a82c0 where a shared unit inlines it.
#include "Common.h"
#include "Matrix.h"
#include "Building.h"
#include "FurnitureMgr.h"
#include "Interior.h"
#include "World.h"
#include <stdlib.h>

// 0x5a82c0 (matrices as CMatrix locals: the scope ends give the original's ~CMatrix calls in its order)

// 0x5a82c0
CEntity* Interior_c::Func_5a82c0(Furniture_c* param_1, int param_2, int param_3, float param_4, int param_5,
                                 float param_6, float* param_7, float* param_8, char param_9) { // thiscall (ecx = the interior), ret 0x24
    Furniture_c* cfg = param_1; // the furniture record: +0xc / +0xd widths, +0x10 can-place-in-front, +0x11 tall, +0x13 max angle
    tEffectInterior* box = this->m_box;
    // param_6 is an int mode (1, 2 or 3, its bits) in the original: fild and cmp read the same slot as an int
    int mode = *(int*)&param_6;
    int wc = (unsigned char)cfg->m_nWidthX;
    int wd = (unsigned char)cfg->m_nWidthY;
    // the two widths in the order the original keeps them: dimA = [ebp-0x18], dimB = [ebp+8]
    int dimA = (mode == 1 || mode == 3) ? wd : wc;
    int dimB = (mode == 1 || mode == 3) ? wc : wd;
    int cell_x = 0; // [ebp+0x28]
    int cell_y = 0; // [ebp-0x14]
    FurnitureItem* entry;
    CEntity* obj = 0;

    if (g_furnitureMan.m_freeList.GetCount() < 1) {
        *param_7 = 0.0f;
        *param_8 = 0.0f;
        return 0;
    }
    if (param_5 == 1 && param_9 == 0 && !this->CheckTilesEmpty(param_2, param_3, dimA, dimB, cfg->m_bCanPlaceInFrontOfWindow)) {
        *param_7 = 0.0f;
        *param_8 = 0.0f;
        return 0;
    }

    CMatrix m_rot; // [ebp-0xb0]: the rotation part of the placement (inline ctor, no call)
    if (cfg->m_nMaxAng == 0) {
        m_rot.SetUnity();
    } else {
        // the half-widths, centred: 0.5 - w / 2 (exact in float)
        float fx = (float)(0.5 - wc * 0.5); // [ebp+0x28]
        float fy = (float)(0.5 - wd * 0.5); // [ebp-0x1c]
        CMatrix m0;                         // [ebp-0x188]
        m0.SetUnity();
        m0.SetTranslate(fx, fy, 0.0f);
        CMatrix m1; // [ebp-0x1d0]
        m1.SetUnity();
        int b = (unsigned char)cfg->m_nMaxAng; // unsigned: the original loads it with movzx (0x5a83f2)
        int r = rand() & 0xffff;
        float t = (float)(r * 3.0517578125e-05);                     // [ebp-0x10]
        float v = (float)(2 * b) * t;                                 // 2b * t, truncated below (_ftol)
        float angle = (float)((double)(float)((int)v - b) * 0.01745329238474369); // degrees to radians
        m1.RotateZ(angle);
        CMatrix m2; // [ebp-0x140]
        m2.SetUnity();
        m2.SetTranslate(-fx, -fy, -0.0f);
        CMatrix t1 = m2 * m1; // [ebp-0x2a8]
        CMatrix t2 = t1 * m0; // [ebp-0x260]
        m_rot = t2;
    }

    CMatrix m3((&this->m_matrix), false); // [ebp-0x218]: CMatrix(rw, owns) on the interior's own rw matrix (+0x18)
    CMatrix m7;                                    // [ebp-0x68]
    m7.SetUnity();
    m7.RotateZ((float)((double)mode * 3.1415927410125732 * 0.5));
    CMatrix m_out; // [ebp-0xf8]: declared after m7 so it is destroyed first, as in the original

    if (mode == 1) {
        cell_x = dimA - 1;
    } else if (mode == 2) {
        cell_x = dimA - 1;
        cell_y = dimB - 1;
    } else if (mode == 3) {
        cell_y = dimB - 1;
    }

    if (param_5 == 0 || param_5 == 1 || param_5 == 2) {
        int bw = (int)box->m_width;
        int bd = (int)box->m_depth;
        int bh = (int)box->m_height;
        float px = (float)(cell_x + param_2) - (float)bw * 0.5f + 0.5f;
        float py = (float)(param_3 + cell_y) - (float)bd * 0.5f + 0.5f;
        float pz;
        if (param_5 == 0) {
            pz = (float)bh * 0.5f - param_4;
        } else {
            pz = -(float)bh * 0.5f + param_4;
        }
        m7.pos.x += px;
        m7.pos.y += py;
        m7.pos.z += pz;
    }

    {
        CMatrix t4 = m3 * m7;   // [ebp-0x260]
        CMatrix t5 = t4 * m_rot; // [ebp-0x2a8]
        m_out = t5;
    }

    entry = (FurnitureItem*)g_furnitureMan.m_freeList.RemoveHead();
    if (entry == 0) {
        *param_7 = 0.0f;
        *param_8 = 0.0f;
        return 0;
    }
    obj = new CBuilding;
    entry->m_pObject = (CObject*)obj;
    // virtual slot 6 (+0x18) of the new object is CEntity::SetModelIndexNoCreate (0x543000), called with the furniture's model id (+0x8)
    obj->SetModelIndexNoCreate((int)cfg->ModelId());
    obj->SetMatrix(&m_out);
    obj->m_areaCode = (unsigned char)m_areaCode; // the byte at this+0x10 goes to the object's +0x2f
    obj->m_flags |= 0x10000u;
    obj->m_flags |= 0x400000u;
    WorldAdd(obj);
    entry->field_c = (short)(unsigned short)param_2;
    entry->field_e = (short)(unsigned short)param_3;
    m_list.AddToFront((CListLink*)entry);
    if (param_5 == 1) {
        this->SetTilesStatus(param_2, param_3, dimA, dimB, cfg->m_bIsTall == 0 ? 5 : 6, 1);
    }
    // the two widths go out as their int bits (sic: the original stores the ints, not floats)
    *(int*)param_7 = dimA;
    *(int*)param_8 = dimB;
    return obj;
}
