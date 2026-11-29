#pragma once
class CPed;
// CAudioEngine: shared class of the units' copies CAudioEngine_4e1, CAudioEngine_4e9, CAudioEngine_4ed, CAudioEngine_4f28, CAudioEngine_4f6, CAudioEngine_501, CAudioEngine_507, CAudioEngine_513, CAudioEngine_513170, CAudioEngine_54eaf0, CAudioEngine_572, CAudioEngine_588190, CAudioEngine_58a690, CAudioEngine_58ac40, CAudioEngine_5900c0, CAudioEngine_593ec0 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAudioEngine {
public:
    void Func_5135b0(int a, int sfx, CPed* ped, int b, float vol, int c, char d, char e); // 0x5135b0 (0x34: a ped's speech, see 0x642950)
    void Func_5130c0(int ev, int a, int b); // 0x5130c0  (from unit_4e9ad7.cpp)
    char Func_512dd0(); // 0x512dd0  (from unit_4ec0a8.cpp)
    void Func_512fb0(class CEntity* a, class CEntity* b, unsigned char surfA, unsigned char surfB, void* colPoint,
                     struct CVector* normal, float impulse, float volume, bool x, bool y); // 0x512fb0 a collision sound
    void Func_512f80(int ev, float a, float b); // 0x512f80  (from unit_4f28bf.cpp)
    void Func_5130f0(int a, int b); // 0x5130f0  (from unit_4ff2d9.cpp)
    void Func_5140f0(int a);        // 0x5140f0  (from unit_4ff2d9.cpp)
    void Func_513970(); // 0x513970  (from unit_5483f0.cpp)
    int* GetRadioStats(); // 0x5131a0  (from unit_568ca0.cpp)
    bool Func_513170();               // 0x513170  (from unit_586ad0.cpp)
    void Func_513100(bool on); // 0x513100  (from unit_586ad0.cpp)
    void Func_513110(bool on); // 0x513110  (from unit_586ad0.cpp)
};
