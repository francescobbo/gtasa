#pragma once
// The real-time shadow manager at 0xcdb260 (name: the RTTI-less unit_73eab0 members Init/Update/Shutdown; the
// per-unit class names CRealTimeShadow_745 / CShadowCamera_745 are kept).
#include "Vector.h"

struct CShadowCamera_745 {
    void Destroy(); // 0x744ae0
    void* SetSize(float size);
    void* SetCenter(CVector* c);
    void DrawOutline();
    void* DrawBorder(unsigned char* rgba);
    void* RenderClump(char* clump);
    void* RenderAtomic(char* atomic); // 0x7452e0
    void ReInitRaster();              // 0x744b60
    void Func_745540();               // 0x745540
    void* DrawDebug(float* rect);     // 0x7455a0
    void* Blur(void* raster);
    void* BlurPasses(void* raster, int n);
    void* ApplyGradient(void* raster);
    void* SetFrameFrom(void* obj);
    void* Create(int log2Size);
    void* MakeGradientRaster();
    char* camera;  // +0x0 RwCamera
    char* texture; // +0x4 RwTexture
    CShadowCamera_745() : camera(0), texture(0) {}
};

struct CRealTimeShadow_745 {
    void Destroy(); // 0x745040
    __declspec(noinline) CShadowCamera_745* GetCam();
    __declspec(noinline) char* GetTexture();
    __declspec(noinline) void* Func_7450b0(unsigned char* rgba);
    bool Create(bool blur, int blurPasses, bool extraBlur);
    CRealTimeShadow_745() {
        owner = 0;
        field_24 = -1;
        light = 0;
        blurPasses = 0;
        blur = 0;
        extraBlur = 0;
        field_4 = 0;
    }
    void* owner;               // +0x0
    short field_4;             // +0x4
    CShadowCamera_745 cam;     // +0x8
    char blur;                 // +0x10
    CShadowCamera_745 blurCam; // +0x14
    int blurPasses;            // +0x1c
    char extraBlur;            // +0x20
    int field_24;              // +0x24
    char* light;               // +0x28 RpLight
    CVector centre;            // +0x2c bounding sphere (object space)
    float radius;              // +0x38
    CVector worldCentre;       // +0x3c
    float worldRadius;         // +0x48
    void* SetLightAngle(float angle, float unused, char update);
    void DrawDebug(int slot, int); // 0x745da0 ret 8: second arg never read
    bool SetShadowedObject(char* e);
    void* Update();
    void Func_745ae0();                        // 0x745ae0 the body of the scalar dtor: Destroy, then both cameras
    CRealTimeShadow_745* Func_745f40(char a0); // 0x745f40 scalar deleting dtor
};
typedef char CRealTimeShadow_745_size_check[sizeof(CRealTimeShadow_745) == 0x4c || sizeof(void*) != 4 ? 1 : -1];

class CRealTimeShadowManager {
public:
    void Func_745190(int shadow);     // 0x745190 (ecx = the manager): shadow = a CRealTimeShadow_745
    void Init();                      // 0x745ea0
    CRealTimeShadow_745* GetRealTimeShadow(char* e); // 0x746070
    void DoShadowThisFrame(char* e);                 // 0x7462e0
    void Update();                                   // 0x7461d0
    void Func_745f70();               // 0x745f70
    void Shutdown();                  // 0x746170
    void Destroy();                   // 0x745e80 (the two cameras' 0x744ae0)
    char initialised;                 // +0x0
    char field_1;                     // +0x1
    CRealTimeShadow_745* shadows[16]; // +0x4
    CShadowCamera_745 camA;           // +0x44
    CShadowCamera_745 camB;           // +0x4c
};
typedef char CRealTimeShadowManager_size_check[sizeof(CRealTimeShadowManager) == 0x54 || sizeof(void*) != 4 ? 1 : -1];
extern CRealTimeShadowManager gRealTimeShadows; // 0xcdb260
