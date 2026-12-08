#pragma once
// The real-time shadow manager at 0xcdb260 (name: the RTTI-less RealTimeShadow.cpp members Init/Update/Shutdown; the
// classes CRealTimeShadow / CShadowCamera: names from gta-reversed RealTimeShadow.h / ShadowCamera.h).
#include "Vector.h"
#include "RwCamera.h"
#include "RwRaster.h"
#include "RwTexture.h"

struct RpClump;
struct RpAtomic;
struct RpLight;

struct CShadowCamera {
    void Destroy(); // 0x744ae0
    void* SetSize(float size);
    void* SetCenter(CVector* c);
    void DrawOutline();
    RwRaster* DrawBorder(unsigned char* rgba);
    RwCamera* RenderClump(RpClump* clump);
    RwCamera* RenderAtomic(RpAtomic* atomic); // 0x7452e0
    void ReInitRaster();              // 0x744b60
    void Func_745540();               // 0x745540
    void* DrawDebug(float* rect);     // 0x7455a0
    void* Blur(void* raster);
    void* BlurPasses(void* raster, int n);
    void* ApplyGradient(RwRaster* raster);
    void* SetFrameFrom(RwObject* obj);
    RwCamera* Create(int log2Size);
    void* MakeGradientRaster();
    RwCamera* camera; // +0x0
    RwTexture* texture; // +0x4
    CShadowCamera() : camera(0), texture(0) {}
};

class CPhysical;
struct CRealTimeShadow {
    void Destroy(); // 0x745040
    __declspec(noinline) CShadowCamera* GetCam();
    __declspec(noinline) RwTexture* GetTexture();
    __declspec(noinline) RwRaster* Func_7450b0(unsigned char* rgba);
    bool Create(bool blur, int blurPasses, bool extraBlur);
    CRealTimeShadow() {
        owner = 0;
        m_nRwObjectType = -1;
        light = 0;
        blurPasses = 0;
        blur = 0;
        extraBlur = 0;
        field_4 = 0;
        field_5 = 0;
    }
    CPhysical* owner;          // +0x0 (the entity whose m_shadow is this)
    char field_4;              // +0x4 wanted this frame (Update fades the shadow in while set, else out)
    char field_5;              // +0x5 fade 0..100 (percent of the intensity)
    CShadowCamera cam;     // +0x8
    char blur;                 // +0x10
    CShadowCamera blurCam; // +0x14
    int blurPasses;            // +0x1c
    char extraBlur;            // +0x20
    int m_nRwObjectType;              // +0x24 (gta-reversed, by use)
    RpLight* light;            // +0x28 RpLight
    CVector centre;            // +0x2c bounding sphere (object space)
    float radius;              // +0x38
    CVector worldCentre;       // +0x3c
    float worldRadius;         // +0x48
    void* SetLightAngle(float angle, float unused, char update);
    void DrawDebug(int slot, int); // 0x745da0 ret 8: second arg never read
    bool SetShadowedObject(CPhysical* e);
    void* Update();
    void Func_745ae0();                        // 0x745ae0 the body of the scalar dtor: Destroy, then both cameras
    CRealTimeShadow* Func_745f40(char a0); // 0x745f40 scalar deleting dtor
};
typedef char CRealTimeShadow_745_size_check[sizeof(CRealTimeShadow) == 0x4c || sizeof(void*) != 4 ? 1 : -1];

class CRealTimeShadowManager {
public:
    // inlined into the static initializer 0x89ccf0 (and its destructor into the atexit function 0x89e040): the two cameras'
    // constructors are empty and 0x744ae0 is their destructor. The zeroing is a loop because our compiler drops plain
    // stores of zero into a zero-initialised global.
    CRealTimeShadowManager() {
        *(volatile char*)&m_bNeedsReinit = 0; // sic: volatile keeps the store
        for (int i = 0; i < 16; i++)
            shadows[i] = 0;
    }
    ~CRealTimeShadowManager() {
        camB.Destroy();
        camA.Destroy();
    }
    void ReturnRealTimeShadow(CRealTimeShadow* shadow);     // 0x745190 (ecx = the manager): shadow = a CRealTimeShadow (gta-reversed, by behaviour)
    void Init();                      // 0x745ea0
    CRealTimeShadow* GetRealTimeShadow(CPhysical* e); // 0x746070
    void DoShadowThisFrame(CPhysical* e);                 // 0x7462e0
    void Update();                                   // 0x7461d0
    void Func_745f70();               // 0x745f70
    void Shutdown();                  // 0x746170
    void Destroy();                   // 0x745e80 (the two cameras' 0x744ae0)
    char initialised;                 // +0x0
    char m_bNeedsReinit;                     // +0x1 (gta-reversed, by use)
    CRealTimeShadow* shadows[16]; // +0x4
    CShadowCamera camA;           // +0x44
    CShadowCamera camB;           // +0x4c
};
typedef char CRealTimeShadowManager_size_check[sizeof(CRealTimeShadowManager) == 0x54 || sizeof(void*) != 4 ? 1 : -1];
extern CRealTimeShadowManager gRealTimeShadows; // 0xcdb260
