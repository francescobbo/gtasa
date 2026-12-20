#include "AEAudioGameState.h"
// AudioZones.cpp (gta-reversed's file and class name): 0x514370-0x514c50, after the audio engine's object.
#include "AudioZones.h"
#include <math.h>
#include <string.h>
#include "Timer.h"

tAudioZoneSphere gAudioSpheres_bfbfe0[3] = {}; // 0xbfbfe0
tAudioZoneBox gAudioBoxes_bfb110[158];         // 0xbfb110 (zero-initialized storage)
int gNumAudioSpheres = 0;                      // 0xbfb108
int gNumAudioBoxes = 0;                        // 0xbfb104
int gActiveAudioSphereIndices[10] = {};        // 0xbfb0d4
int gNumActiveAudioSpheres = 0;                // 0xbfb100
int gActiveAudioBoxIndices[10] = {};           // 0xbfb0ac
int gNumActiveAudioBoxes = 0;                  // 0xbfb0fc
float gAudioZonePos_bfc034[3] = {};            // 0xbfc034

// 0x514370
float tAudioZoneBox::GetMinX() { return m_Min[0] * 0.125; }

// 0x514390
float tAudioZoneBox::GetMinY() { return m_Min[1] * 0.125; }

// 0x5143b0
float tAudioZoneBox::GetMinZ() { return m_Min[2] * 0.125; }

// 0x5143d0
float tAudioZoneBox::GetMaxX() { return m_Max[0] * 0.125; }

// 0x5143f0
float tAudioZoneBox::GetMaxY() { return m_Max[1] * 0.125; }

// 0x514410
float tAudioZoneBox::GetMaxZ() { return m_Max[2] * 0.125; }

// 0x514430
void tAudioZoneBox::SetMin(float a0, float a1, float a2) {
    m_Min[0] = (int)(a0 * 8.0);
    m_Min[1] = (int)(a1 * 8.0);
    m_Min[2] = (int)(8.0 * a2);
}

// 0x514470
void tAudioZoneBox::SetMax(float a0, float a1, float a2) {
    m_Max[0] = (int)(a0 * 8.0);
    m_Max[1] = (int)(a1 * 8.0);
    m_Max[2] = (int)(8.0 * a2);
}

// 0x5144c0
void CAudioZones::Init() {
    gNumAudioSpheres = 0;
    gNumAudioBoxes = 0;
    gNumActiveAudioSpheres = 0;
    gNumActiveAudioBoxes = 0;
}

// 0x5144e0
void CAudioZones::RegisterAudioSphere(const char* name, short id, bool on, float x, float y, float z, float r) {
    strcpy(gAudioSpheres_bfbfe0[gNumAudioSpheres].m_szName, name);
    gAudioSpheres_bfbfe0[gNumAudioSpheres].m_nAudioZone = id;
    gAudioSpheres_bfbfe0[gNumAudioSpheres].m_Flags = (on & 1) | (gAudioSpheres_bfbfe0[gNumAudioSpheres].m_Flags & 0xfffe);
    gAudioSpheres_bfbfe0[gNumAudioSpheres].m_Centre.x = x;
    gAudioSpheres_bfbfe0[gNumAudioSpheres].m_Centre.y = y;
    gAudioSpheres_bfbfe0[gNumAudioSpheres].m_Centre.z = z;
    gAudioSpheres_bfbfe0[gNumAudioSpheres].m_fRadius = r;
    gNumAudioSpheres++;
}

// 0x514570
void CAudioZones::RegisterAudioBox(const char* name, short id, bool on, float x1, float y1, float z1, float x2,
                                   float y2, float z2) {
    tAudioZoneBox* box = &gAudioBoxes_bfb110[gNumAudioBoxes];
    strcpy(box->m_szName, name);
    gAudioBoxes_bfb110[gNumAudioBoxes].m_nAudioZone = id;
    gAudioBoxes_bfb110[gNumAudioBoxes].m_Flags = (on & 1) | (gAudioBoxes_bfb110[gNumAudioBoxes].m_Flags & 0xfffe);
    box->m_Min[0] = (short)(x1 * 8.0);
    box->m_Min[1] = (short)(y1 * 8.0);
    box->m_Min[2] = (short)(z1 * 8.0);
    box->m_Max[0] = (short)(x2 * 8.0);
    box->m_Max[1] = (short)(y2 * 8.0);
    box->m_Max[2] = (short)(z2 * 8.0);
    gNumAudioBoxes++;
}

// the zones named name on (bit 0 of the flags) or off: spheres, then boxes
// 0x514630
void CAudioZones::SwitchAudioZone(const char* name, unsigned char on) {
    for (int i = 0; i < gNumAudioSpheres; i++) {
        tAudioZoneSphere* s = &gAudioSpheres_bfbfe0[i];
        if (!_stricmp(name, s->m_szName))
            s->m_Flags = (on & 1) | (s->m_Flags & 0xfffe);
    }
    for (int i = 0; i < gNumAudioBoxes; i++)
        if (!_stricmp(name, gAudioBoxes_bfb110[i].m_szName))
            gAudioBoxes_bfb110[i].m_Flags = (on & 1) | (gAudioBoxes_bfb110[i].m_Flags & 0xfffe);
}

// the active audio zones (up to 10 spheres, 10 boxes) at (x, y, z): when forced, every 16th frame or
// after moving 20 units
// 0x5146d0
void CAudioZones::Update(bool force, CVector pos) {
    if (!force && (CTimer::m_FrameCounter & 0xf) != 6) {
        float dx = pos.x - gAudioZonePos_bfc034[0], dy = pos.y - gAudioZonePos_bfc034[1], dz = pos.z - gAudioZonePos_bfc034[2];
        if (sqrt(dy * dy + dx * dx + dz * dz) < 20.0f)
            return;
    }
    gAudioZonePos_bfc034[0] = pos.x;
    gAudioZonePos_bfc034[1] = pos.y;
    gAudioZonePos_bfc034[2] = pos.z;
    gNumActiveAudioSpheres = 0;
    gNumActiveAudioBoxes = 0;
    for (int i = 0; i < gNumAudioSpheres; i++) {
        tAudioZoneSphere* s = &gAudioSpheres_bfbfe0[i];
        if (s->m_Flags & 1) {
            float dx = pos.x - s->m_Centre.x, dy = pos.y - s->m_Centre.y, dz = pos.z - s->m_Centre.z;
            if (sqrt(dy * dy + dx * dx + dz * dz) < s->m_fRadius && gNumActiveAudioSpheres < 10)
                gActiveAudioSphereIndices[gNumActiveAudioSpheres++] = i;
        }
    }
    for (int i = 0; i < gNumAudioBoxes; i++) {
        tAudioZoneBox* b = &gAudioBoxes_bfb110[i];
        if ((b->m_Flags & 1) && b->m_Min[0] * 0.125 < pos.x && pos.x < b->m_Max[0] * 0.125 && b->m_Min[1] * 0.125 < pos.y && pos.y < b->m_Max[1] * 0.125 && b->m_Min[2] * 0.125 < pos.z && pos.z < b->m_Max[2] * 0.125 && gNumActiveAudioBoxes < 10)
            gActiveAudioBoxIndices[gNumActiveAudioBoxes++] = i;
    }
}

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x5144b0
void* __fastcall Func_5144b0(void* self) { return self; }
