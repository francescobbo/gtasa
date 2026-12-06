#pragma once
#include "Vector.h"
// gta-reversed's audio zones (Audio/AudioZones.h): named spheres and boxes that scripts switch on and off;
// Update collects the active ones around a position (at most 10 of each).
struct tAudioZoneData {
    char m_szName[8];   // +0x0
    short m_nAudioZone; // +0x8
    short m_Flags;      // +0xa bit 0: active (gta-reversed: m_IsActive : 1)
};
struct tAudioZoneSphere : tAudioZoneData {
    CVector m_Centre; // +0xc
    float m_fRadius;  // +0x18
};
struct tAudioZoneBox : tAudioZoneData {
    short m_Min[3]; // +0xc position x 8
    short m_Max[3]; // +0x12 position x 8
    // Steam-only accessors (inlined in the 1.0 exe); names from behaviour
    float GetMinX();                        // 0x514370
    float GetMinY();                        // 0x514390
    float GetMinZ();                        // 0x5143b0
    float GetMaxX();                        // 0x5143d0
    float GetMaxY();                        // 0x5143f0
    float GetMaxZ();                        // 0x514410
    void SetMin(float x, float y, float z); // 0x514430
    void SetMax(float x, float y, float z); // 0x514470
};
typedef char tAudioZoneSphere_size_check[sizeof(tAudioZoneSphere) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
typedef char tAudioZoneBox_size_check[sizeof(tAudioZoneBox) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

class CAudioZones {
public:
    static void Init();                                                                                       // 0x5144c0
    static void RegisterAudioSphere(const char* name, short id, bool on, float x, float y, float z, float r); // 0x5144e0
    static void RegisterAudioBox(const char* name, short id, bool on, float x1, float y1, float z1, float x2, float y2,
                                 float z2);                          // 0x514570
    static void SwitchAudioZone(const char* name, unsigned char on); // 0x514630
    static void Update(bool force, float x, float y, float z);       // 0x5146d0
};

extern tAudioZoneSphere gAudioSpheres_bfbfe0[3]; // 0xbfbfe0
extern tAudioZoneBox gAudioBoxes_bfb110[158];    // 0xbfb110
extern int gNumAudioSpheres;                     // 0xbfb108
extern int gNumAudioBoxes;                       // 0xbfb104
extern int gActiveAudioSphereIndices[10];        // 0xbfb0d4
extern int gNumActiveAudioSpheres;               // 0xbfb100
extern int gActiveAudioBoxIndices[10];           // 0xbfb0ac
extern int gNumActiveAudioBoxes;                 // 0xbfb0fc
extern float gAudioZonePos_bfc034[3];            // 0xbfc034
