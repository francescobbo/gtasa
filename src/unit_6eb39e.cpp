// Static initializers (and their globals) of unit 0x6eb39e, whose file is being split:
// temporary home, to be merged into the unit's file.
// Also the first game function of the unit written so far (CBike, by the callers' use).
#include "Vector.h"
#include <math.h>

class CEntity;
bool Func_5807f0_6ed(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                     bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0 vertical line test
CVector* CrossProduct_6ed(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
struct CBike_6ed {
    char* GetColModel(); // 0x545010 bounding box min +0, max +0xc
    void BikeSetup();
};
// the bike put on the ground: vertical line tests (5 above to 5 below) under its front (col max y) and
// rear (col min y) ends give the wheels' surfaces (+0x544 / +0x570), the touched entity (+0x48c, its
// +0x1c bits 30 / 31 copied) and heights; the matrix pitched to them, the position halfway plus the
// vtable's height above road (slot 53)
// 0x6edb00
void CBike_6ed::BikeSetup() {
    char* b = (char*)this;
    float front = *(float*)(GetColModel() + 0x10);
    float rear = -*(float*)(GetColModel() + 4);
    float* m = *(float**)(b + 0x14);
    CVector fwd = {m[4], m[5], m[6]};
    float* pos = m ? m + 12 : (float*)(b + 4);
    float rx = pos[0] - fwd.x * rear, ry = pos[1] - fwd.y * rear;
    float fx = pos[0] + fwd.x * front, fy = pos[1] + fwd.y * front;
    char col[0x2c];
    CEntity* hit;
    CVector p;
    float fz, rz;
    p.x = fx;
    p.y = fy;
    p.z = pos[2] + 5.0f;
    if (Func_5807f0_6ed(&p, pos[2] - 5.0f, col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        fz = *(float*)(col + 8);
        *(int*)(b + 0x544) = *(unsigned char*)(col + 0x25);
        *(CEntity**)(b + 0x48c) = hit;
        unsigned hf = *(unsigned*)((char*)hit + 0x1c);
        *(unsigned*)(b + 0x1c) ^= (*(unsigned*)(b + 0x1c) ^ hf) & 0x40000000;
        *(unsigned*)(b + 0x1c) = (hf ^ *(unsigned*)(b + 0x1c)) & 0x7fffffff ^ hf;
    } else {
        fz = pos[2];
    }
    p.x = rx;
    p.y = ry;
    p.z = pos[2] + 5.0f;
    if (Func_5807f0_6ed(&p, pos[2] - 5.0f, col, &hit, 1, 0, 0, 0, 0, 0, 0)) {
        rz = *(float*)(col + 8);
        *(int*)(b + 0x570) = *(unsigned char*)(col + 0x25);
        *(CEntity**)(b + 0x48c) = hit;
        unsigned hf = *(unsigned*)((char*)hit + 0x1c);
        *(unsigned*)(b + 0x1c) ^= (*(unsigned*)(b + 0x1c) ^ hf) & 0x40000000;
        *(unsigned*)(b + 0x1c) = (hf ^ *(unsigned*)(b + 0x1c)) & 0x7fffffff ^ hf;
    } else {
        rz = pos[2];
    }
    double len = rear + front;
    float a = (float)atan((fz - rz) / len);
    float c = (float)cos(a);
    m[0] = (float)((fy - ry) / len);
    m[1] = (float)-((fx - rx) / len);
    m[2] = 0.0f;
    m[4] = -c * m[1];
    m[5] = c * m[0];
    m[6] = (float)sin(a);
    CVector t;
    CVector* at = CrossProduct_6ed(&t, (CVector*)m, (CVector*)(m + 4));
    m[8] = at->x;
    m[9] = at->y;
    m[10] = at->z;
    float nx = (float)((fx + rx) * 0.5), ny = (float)((fy + ry) * 0.5);
    float nz = (float)((fz + rz) * 0.5);
    typedef float(__thiscall * HeightAboveRoad)(char*);
    nz = (*(HeightAboveRoad*)(*(char**)b + 0xd4))(b) + nz;
    float* mm = *(float**)(b + 0x14);
    if (mm) {
        mm[12] = nx;
        mm[13] = ny;
        mm[14] = nz;
    } else {
        *(float*)(b + 4) = nx;
        *(float*)(b + 8) = ny;
        *(float*)(b + 0xc) = nz;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94a570; // 0x94a570
// 0x89c5e0 target: ??__Eg_ca8898@@YAXXZ
float g_ca8898 = g_94a570 * 10.0; // 0xca8898
