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
#include <stdio.h>
#include <math.h>

// Unit 0x73be00-0x73e810 (split from platform/unit_70a21d.cpp; start: low objmap boundary): occluders.
extern int g_cd4578_73b; // 0xcd4578
extern int g_cd42a4_73b; // 0xcd42a4
extern int g_94d168_73b[4];             // 0x94d168
// 0x73be00
void Func_73be00() {
    g_cd4578_73b = 0;
    g_cd42a4_73b = 0;
    g_94d168_73b[0] = 0xffff;
    g_94d168_73b[1] = 0xffff;
    g_94d168_73b[2] = 0xffff;
    g_94d168_73b[3] = 0xffff;
}

// Occlusion volumes (0x12): centre * 4, length / width / height * 4 (shorts), angles (bytes, 256 per
// turn), and (outside volumes only) flags bit 15 + link to the previous one. 1000 outside at 0xcd4580
// (count 0xcd4578), 40 interior at 0xcd42a8 (count 0xcd42a4). Fields by offset.
struct COccluder_73b {
    short x, y, z, length, width, height;
    unsigned char rotZ, rotY, rotX, pad;
    unsigned short flagsAndNext;
};
extern COccluder_73b gOccluders_cd4580[1000];         // 0xcd4580
extern int gNumOccluders_cd4578;                       // 0xcd4578
extern COccluder_73b gInteriorOccluders_cd42a8[40];    // 0xcd42a8
extern int gNumInteriorOccluders_cd42a4;               // 0xcd42a4
extern short gOccluderListHead_94d168;                 // 0x94d168
static float WrapAngle_73b(float a) {
    while (a < 0.0f)
        a += 360.0;
    while (a > 360.0f)
        a -= 360.0;
    return a;
}
// adds an occlusion volume (needs at least two non-zero sizes)
// 0x73be40
void AddOccluder_73be40(float x, float y, float z, float w, float l, float h, float rz, float ry, float rx,
                        int flags, bool interior) {
    int il = (int)fabsf(l), iw = (int)fabsf(w), ih = (int)fabsf(h);
    int zeros = 0;
    if (!il)
        zeros = 1;
    if (!iw)
        zeros++;
    if (!ih)
        zeros++;
    if (zeros > 1)
        return;
    rz = WrapAngle_73b(rz) * 0.017453292384743690f;
    ry = WrapAngle_73b(ry) * 0.017453292384743690f;
    rx = WrapAngle_73b(rx) * 0.017453292384743690f;
    COccluder_73b* o;
    if (!interior) {
        if (gNumOccluders_cd4578 >= 1000)
            return;
        o = &gOccluders_cd4580[gNumOccluders_cd4578];
    } else {
        if (gNumInteriorOccluders_cd42a4 >= 40)
            return;
        o = &gInteriorOccluders_cd42a8[gNumInteriorOccluders_cd42a4];
    }
    o->x = (short)(x * 4.0);
    o->y = (short)(y * 4.0);
    o->z = (short)(z * 4.0);
    o->length = (short)(il * 4.0);
    o->width = (short)(iw * 4.0);
    o->height = (short)(ih * 4.0);
    o->rotX = (unsigned char)(int)(rx * 40.743663787841797);
    o->rotY = (unsigned char)(int)(ry * 40.743663787841797);
    o->rotZ = (unsigned char)(int)(rz * 40.743663787841797);
    if (interior) {
        gNumInteriorOccluders_cd42a4++;
        return;
    }
    if (flags)
        o->flagsAndNext |= 0x8000;
    else
        o->flagsAndNext &= 0x7fff;
    o->flagsAndNext ^= (o->flagsAndNext ^ gOccluderListHead_94d168) & 0x7fff;
    gOccluderListHead_94d168 = (short)gNumOccluders_cd4578;
    gNumOccluders_cd4578++;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d110; // 0x94d110
// 0x89cbb0 target: ??__Eg_cd41b4@@YAXXZ
float g_cd41b4 = g_94d110 * 10.0; // 0xcd41b4
