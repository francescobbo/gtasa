#pragma once
#include "AECollision.h" // the engine's member entities (AEAudioEntity.h)
struct CVector;
class CPed;
class CEntity;
class CObject;
// CAudio: shared class of the units' copies CAudio_45b, CAudio_46d3, CAudio_47b, CAudio_5141, CAudio_517e30, CAudio_536, CAudio_54e920, CAudio_558, CAudio_586f50, CAudio_59d, CAudio_5cb, CAudio_5cc, CAudio_5fd, CAudio_738, CAudio_76d, CAudio_991, CAudio_9f1, CAudio_a26, CAudio_c7, CAudio_d10, CAudio_f, CAudio_la, CAudio_lb9 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAudio {
public:
    bool Func_5132f0(); // 0x5132f0 a thunk that loads its own ecx (0x91e68c)
    void Func_5134c0(unsigned char slot, char* obj); // 0x5134c0  (from unit_47a1b1.cpp)
    void Func_513580(int event, CEntity* e, float a, float b); // 0x513580  (from unit_568ca0.cpp)
    void ReportFrontendAudioEvent(int ev, float a, float b); // 0x512f80  (from unit_458e20.cpp)
    void Func_513490(int slot); // 0x513490  (from unit_46ad39.cpp)
    void Func_513320(char a);                            // 0x513320  (from unit_47a1b1.cpp)
    int  Func_513340();                                  // 0x513340  (from unit_47a1b1.cpp)
    void Func_5134b0(unsigned char slot, char* ped);     // 0x5134b0  (from unit_47a1b1.cpp)
    void Func_514250(int track);                         // 0x514250  (from unit_47a1b1.cpp)
    void Func_5133b0(int a); // 0x5133b0  (from unit_512cae.cpp)
    void Func_514130(int track, int a); // 0x514130  (from unit_512cae.cpp)
    void Func_512df0(); // 0x512df0  (from unit_5483f0.cpp)
    void Func_5134f0(int ev, void* entity); // 0x5134f0  (from Physical.cpp)
    void Func_513cf0(); // 0x513cf0  (from unit_586ad0.cpp)
    void SetMusicVolume_513ae0(float v); // 0x513ae0  (from unit_586ad0.cpp)
    void Func_512f60(); // 0x512f60  (from unit_5c04d8.cpp)
    void Func_513210(); // 0x513210  (from unit_5c04d8.cpp)
    void Func_513060(CPed* p, float v, int a); // 0x513060  (from unit_5fc40e.cpp)
    void Func_513040(int ev, CVector* pos); // 0x513040  (from unit_738350.cpp)
    void Func_513390(unsigned char a); // 0x513390  (from unit_47a1b1.cpp)
    void Func_513520(unsigned short sfx, char* ped); // 0x513520  (from unit_47a1b1.cpp)
    void Func_514110(char v); // 0x514110  (from unit_47a1b1.cpp)
    void Func_513430(int slot, int id); // 0x513430  (from unit_47a1b1.cpp)
    char Func_513440(int slot);   // 0x513440  (from unit_47a1b1.cpp)
    void Func_513450(int slot);   // 0x513450  (from unit_47a1b1.cpp)
    bool Func_513460(int slot);   // 0x513460  (from unit_47a1b1.cpp)
    void Func_5134e0(int sfx, float* pos); // 0x5134e0  (from unit_47a1b1.cpp)
    char Func_5131c0(); // 0x5131c0 (current station)  (from unit_47a1b1.cpp)
    char* Func_513350(); // 0x513350  (from unit_46f3a0.cpp)
    void Func_512fb0(CEntity* a, CEntity* b, unsigned char surfA, unsigned char surfB, void* colPoint,
                     CVector* normal, float impulse, float volume, bool x, bool y); // 0x512fb0 a collision sound  (from Physical.cpp)
    void Func_513030(CObject* o); // 0x513030 (an object breaking, 0x5b86b0)
    void Func_5130d0(CObject* o); // 0x5130d0 (a swinging object, 0x5b9320)
    void Func_5130f0(int a, int b);              // 0x5130f0  (from unit_4d9422.cpp)
    void Func_5140c0(unsigned char station, int a); // 0x5140c0  (from unit_4d9422.cpp)
    char Func_5133a0();                          // 0x5133a0  (from unit_4f321f.cpp)
    bool Func_513410();                          // 0x513410  (from unit_4f321f.cpp)
    bool Func_513420();                          // 0x513420  (from unit_4f321f.cpp)
    int Func_513470(int i);                      // 0x513470 (0x4f7980 on +0x2a0)  (from unit_4f321f.cpp)
    void* Func_513480(int i);                    // 0x513480 (0x4f7e70 on +0x2a0)  (from unit_4f321f.cpp)
    void Func_512e80(char v); // 0x512e80  (from unit_512cae.cpp)
    void Func_512eb0(char v); // 0x512eb0  (from unit_512cae.cpp)
    void Func_513100(char v); // 0x513100  (from unit_512cae.cpp)
    void Func_513110(char v); // 0x513110  (from unit_512cae.cpp)
    const char* RadioStationName(unsigned char station); // 0x513180  (from unit_512cae.cpp)
    void Func_5140f0(int a); // 0x5140f0  (from unit_512cae.cpp)
    bool Func_513370(); // 0x513370  (from unit_77c230.cpp)
    void Func_513640(); // 0x513640  (from unit_77c230.cpp)
    void Func_513670(); // 0x513670  (from unit_77c230.cpp)
    void Func_513680(); // 0x513680  (from unit_77c230.cpp)
    void Func_513b50(); // 0x513b50  (from unit_77c230.cpp)
    void Func_513f40(); // 0x513f40  (from unit_77c230.cpp)
    // src/audio/unit_512cae.cpp: wrappers onto the member entities
    void Func_512f20(float v); // 0x512f20 (0x4e3b00 of the audio hardware)
    void Func_512f40(float v); // 0x512f40 (0x4e3b10 of the audio hardware)
    void Func_513000(CEntity* e, unsigned char surface, CVector* pos, float angle); // 0x513000
    void Func_513090(CVector pos, float vol); // 0x513090
    void Func_5130c0(int ev, int a, int entity); // 0x5130c0
    void Func_513140(int a);   // 0x513140 (radio 0x4f3810)
    void Func_513190(int a, int b); // 0x513190 (radio 0x4f3860)
    void Func_5134a0(unsigned char slot, void* pos); // 0x5134a0
    void Func_5134d0(unsigned char slot, char* obj); // 0x5134d0
    void Func_513550(int ev, void* entity); // 0x513550
    short Func_5135b0(int a, int b, int c, int d, float e, int f, char g, char h); // 0x5135b0 (+0x1e38's 0x4f12f0)
    void Func_513ea0(); // 0x513ea0 stops everything (sounds, front-end events 0x24 / 0x23, mission slots, weather)
    // members (0x513890 constructs them, 0x512cb0 destroys them)
    char pad_0[0xb4];
    CAEFrontendAudioEntity m_frontendAudio;   // +0xb4
    CAEScriptAudioEntity m_scriptAudio;       // +0x2a0
    CAECollisionAudioEntity m_collisionAudio; // +0x4bc
    char pad_coll[0x1e34 - 0x4bc - sizeof(CAECollisionAudioEntity)];
    CAEGlobalWeaponAudioEntity* m_globalWeaponAudio; // +0x1e34
    CAEPedSpeechAudioEntity m_pedlessSpeechAudio;     // +0x1e38 really a CAEPedlessSpeechAudioEntity (0x4f1230; its class is in AEPedSpeechAudioEntity.cpp)
    char pad_1f38[0x1f50 - 0x1f38];
    CAEDoorAudioEntity m_doorAudio;           // +0x1f50
};
