#pragma once

// declared for the units that call them (tools/declhome.py --move)
struct RwRect;
extern int gNumTexPools;                         // 0xd13c70
void DestroyCameraAndRasters(RwCamera* cam);                                            // 0x763e50: camera destroy
void FreeD3dPools_54b();                                // 0x764b60
void* Func_763c20(void* obj, RwInt32, RwInt32);                                     // 0x763c20
void* Func_763c40(void* dst, const void* src, RwInt32, RwInt32);                    // 0x763c40
RwInt32 Func_763c90(const void* obj, RwInt32 offset, RwInt32 size);                 // 0x763c90 (the stream size callback)
int Func_763ca0();  // 0x763ca0
void Func_7646e0(int a);       // 0x7646e0
void Func_764920(int a);       // 0x764920
void Func_764a50();                                                     // 0x764a50
int GetPipelineId(RpAtomic* atomic);                    // 0x763d10
void ReleasePooledD3DResources();                        // 0x764c70
void SetD3DResourcePooling(char on);                                                                                                                                                   // 0x764d40
void SetPipelineId(RpAtomic* atomic, int id);                                            // 0x763d30
extern char gD3DResourcePooling; // 0x94d86c: texture pooling on

// declared for the units that call them (tools/declhome.py --move)
struct RwRect;
void CameraSize(RwCamera* cam, RwRect* rect, float viewWindow, float aspect); // 0x763d50
