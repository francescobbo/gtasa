#pragma once
// RenderWare 3.6 API as the exe links it: one declaration per function, with the SDK's prototype (rwcore.h, rwplcore.h, rpworld.h,
// rphanim.h, rpskin.h, rtanim.h, rtquat.h, rtdict.h; the copy in ~/Projects/gta-reversed is an allowed name/prototype source).
// Each line carries the address of the function in gta-sa.exe. All of them are plain cdecl C++ functions (no extern "C"):
// tools/exe/build.py maps a declaration to its address by the `// 0x` comment, not by the mangled name.
// Types that exist as structs in the tree come from their own headers; the others are forward-declared (used by pointer only).
// Names: SDK names. Where the tree used another name for the address, that is noted on the line.
#include "RwCamera.h" // RwV2d, RwV3d, RwMatrix, RwGlobals.h (RwBool, RwInt32, RwUInt32, RwReal), rw_min.h (RwObject, RwFrame)

typedef unsigned char RwUInt8;
typedef char RwChar;
typedef unsigned short RwImVertexIndex;

struct RpClump;
struct RpAtomic;
struct RpGeometry;
struct RpMaterial;
struct RpMaterialList;
struct RpMorphTarget;
struct RpTriangle;
struct RpWorld;
struct RpLight;
struct RpSkin;
struct RpHAnimHierarchy;
struct RtAnimInterpolator;
struct RtAnimAnimation;
struct RtAnimInterpolatorInfo;
struct RtQuat;
struct RtQuatSlerpCache;
struct RtDict;
struct RtDictSchema;
struct RwCamera;
struct RwRaster;
struct RwImage;
struct RwTexture;
struct RwTexDictionary;
struct RwStream;
struct RwChunkHeaderInfo;
struct RwFileFunctions;
struct RwIm2DVertex;
struct RwIm3DVertex;
struct RwMatrixWeights;
struct RwRGBA;
struct RwRGBAReal {
    float red, green, blue, alpha;
};
struct RwSphere { // rwplcore.h
    RwV3d center; // +0x0
    RwReal radius; // +0xc
};

// SDK enums (names and values from rwplcore.h / rwcore.h / rpworld.h; the FORCEENUMSIZEINT members left out)
enum RwRenderState {
    rwRENDERSTATENARENDERSTATE = 0,
    rwRENDERSTATETEXTURERASTER,
    rwRENDERSTATETEXTUREADDRESS,
    rwRENDERSTATETEXTUREADDRESSU,
    rwRENDERSTATETEXTUREADDRESSV,
    rwRENDERSTATETEXTUREPERSPECTIVE,
    rwRENDERSTATEZTESTENABLE,
    rwRENDERSTATESHADEMODE,
    rwRENDERSTATEZWRITEENABLE,
    rwRENDERSTATETEXTUREFILTER,
    rwRENDERSTATESRCBLEND,
    rwRENDERSTATEDESTBLEND,
    rwRENDERSTATEVERTEXALPHAENABLE,
    rwRENDERSTATEBORDERCOLOR,
    rwRENDERSTATEFOGENABLE,
    rwRENDERSTATEFOGCOLOR,
    rwRENDERSTATEFOGTYPE,
    rwRENDERSTATEFOGDENSITY,
    rwRENDERSTATECULLMODE = 20,
    rwRENDERSTATESTENCILENABLE,
    rwRENDERSTATESTENCILFAIL,
    rwRENDERSTATESTENCILZFAIL,
    rwRENDERSTATESTENCILPASS,
    rwRENDERSTATESTENCILFUNCTION,
    rwRENDERSTATESTENCILFUNCTIONREF,
    rwRENDERSTATESTENCILFUNCTIONMASK,
    rwRENDERSTATESTENCILFUNCTIONWRITEMASK,
    rwRENDERSTATEALPHATESTFUNCTION,
    rwRENDERSTATEALPHATESTFUNCTIONREF,
};

enum RwShadeMode {
    rwSHADEMODENASHADEMODE = 0,
    rwSHADEMODEFLAT,
    rwSHADEMODEGOURAUD,
};

enum RwTextureFilterMode {
    rwFILTERNAFILTERMODE = 0,
    rwFILTERNEAREST,
    rwFILTERLINEAR,
    rwFILTERMIPNEAREST,
    rwFILTERMIPLINEAR,
    rwFILTERLINEARMIPNEAREST,
    rwFILTERLINEARMIPLINEAR,
};

enum RwTextureAddressMode {
    rwTEXTUREADDRESSNATEXTUREADDRESS = 0,
    rwTEXTUREADDRESSWRAP,
    rwTEXTUREADDRESSMIRROR,
    rwTEXTUREADDRESSCLAMP,
    rwTEXTUREADDRESSBORDER,
};

enum RwBlendFunction {
    rwBLENDNABLEND = 0,
    rwBLENDZERO,
    rwBLENDONE,
    rwBLENDSRCCOLOR,
    rwBLENDINVSRCCOLOR,
    rwBLENDSRCALPHA,
    rwBLENDINVSRCALPHA,
    rwBLENDDESTALPHA,
    rwBLENDINVDESTALPHA,
    rwBLENDDESTCOLOR,
    rwBLENDINVDESTCOLOR,
    rwBLENDSRCALPHASAT,
};

enum RwCullMode {
    rwCULLMODENACULLMODE = 0,
    rwCULLMODECULLNONE,
    rwCULLMODECULLBACK,
    rwCULLMODECULLFRONT,
};

enum RwPrimitiveType {
    rwPRIMTYPENAPRIMTYPE = 0,
    rwPRIMTYPELINELIST = 1,
    rwPRIMTYPEPOLYLINE = 2,
    rwPRIMTYPETRILIST = 3,
    rwPRIMTYPETRISTRIP = 4,
    rwPRIMTYPETRIFAN = 5,
    rwPRIMTYPEPOINTLIST = 6,
};

enum RwOpCombineType {
    rwCOMBINEREPLACE = 0,
    rwCOMBINEPRECONCAT,
    rwCOMBINEPOSTCONCAT,
};

enum RwFogType {
    rwFOGTYPENAFOGTYPE = 0,
    rwFOGTYPELINEAR,
    rwFOGTYPEEXPONENTIAL,
    rwFOGTYPEEXPONENTIAL2,
};

enum RwStencilOperation {
    rwSTENCILOPERATIONNASTENCILOPERATION = 0,
    rwSTENCILOPERATIONKEEP,
    rwSTENCILOPERATIONZERO,
    rwSTENCILOPERATIONREPLACE,
    rwSTENCILOPERATIONINCRSAT,
    rwSTENCILOPERATIONDECRSAT,
    rwSTENCILOPERATIONINVERT,
    rwSTENCILOPERATIONINCR,
    rwSTENCILOPERATIONDECR,
};

enum RwStencilFunction {
    rwSTENCILFUNCTIONNASTENCILFUNCTION = 0,
    rwSTENCILFUNCTIONNEVER,
    rwSTENCILFUNCTIONLESS,
    rwSTENCILFUNCTIONEQUAL,
    rwSTENCILFUNCTIONLESSEQUAL,
    rwSTENCILFUNCTIONGREATER,
    rwSTENCILFUNCTIONNOTEQUAL,
    rwSTENCILFUNCTIONGREATEREQUAL,
    rwSTENCILFUNCTIONALWAYS,
};

enum RwAlphaTestFunction {
    rwALPHATESTFUNCTIONNAALPHATESTFUNCTION = 0,
    rwALPHATESTFUNCTIONNEVER,
    rwALPHATESTFUNCTIONLESS,
    rwALPHATESTFUNCTIONEQUAL,
    rwALPHATESTFUNCTIONLESSEQUAL,
    rwALPHATESTFUNCTIONGREATER,
    rwALPHATESTFUNCTIONNOTEQUAL,
    rwALPHATESTFUNCTIONGREATEREQUAL,
    rwALPHATESTFUNCTIONALWAYS,
};

enum RwStreamType {
    rwNASTREAM = 0,
    rwSTREAMFILE,
    rwSTREAMFILENAME,
    rwSTREAMMEMORY,
    rwSTREAMCUSTOM,
};

enum RwStreamAccessType {
    rwNASTREAMACCESS = 0,
    rwSTREAMREAD,
    rwSTREAMWRITE,
    rwSTREAMAPPEND,
};

enum RwCameraProjection {
    rwNACAMERAPROJECTION = 0,
    rwPERSPECTIVE = 1,
    rwPARALLEL = 2,
};

enum RwCameraClearMode {
    rwCAMERACLEARIMAGE = 0x1,
    rwCAMERACLEARZ = 0x2,
    rwCAMERACLEARSTENCIL = 0x4,
};

enum RpLightType {
    rpNALIGHTTYPE = 0,
    rpLIGHTDIRECTIONAL,
    rpLIGHTAMBIENT,
    rpLIGHTPOINT = 0x80, // rpLIGHTPOSITIONINGSTART
    rpLIGHTSPOT,
    rpLIGHTSPOTSOFT,
};

typedef RpAtomic* (*RpAtomicCallBack)(RpAtomic* atomic, void* data);
typedef RpMaterial* (*RpMaterialCallBack)(RpMaterial* material, void* data);
typedef RwFrame* (*RwFrameCallBack)(RwFrame* frame, void* data);
typedef RwObject* (*RwObjectCallBack)(RwObject* object, void* data);
typedef RwTexture* (*RwTextureCallBack)(RwTexture* texture, void* data);
typedef RwTexture* (*RwTextureCallBackFind)(const RwChar* name);
typedef int RpMatFXMaterialFlags; // enum in the SDK (rpmatfx.h)
typedef signed char RwInt8;
struct RxPipeline;
typedef RxPipeline RxLockedPipe; // rwcore.h: a locked pipeline is the same object
struct RwFreeList;
struct RxPipelineNode;
struct RxNodeDefinition { // rwcore.h; only the first member is declared
    RwChar* name; // +0x0
};
struct RxD3D9VertexStream;
struct RxD3D9ResEntryHeader;
struct RwResEntry;
struct RwSurfaceProperties; // RpMaterial.h
struct RwSubSystemInfo { // rwplcore.h
    RwChar name[80]; // +0x0
};
struct RwEngineOpenParams { // rwplcore.h: what RwEngineOpen hands the device (on D3D9 the window)
    void* displayID; // +0x0
};
struct RwVideoMode;
struct rwFrameList { // rwcore.h: the frames of a clump being streamed (the array _rwFrameListStreamRead fills)
    RwFrame** frames;  // +0x0
    RwInt32 numFrames; // +0x4
};

// plugin registration callbacks (rwplcore.h)
typedef void* (*RwPluginObjectConstructor)(void* object, RwInt32 offsetInObject, RwInt32 sizeInObject);
typedef void* (*RwPluginObjectDestructor)(void* object, RwInt32 offsetInObject, RwInt32 sizeInObject);
typedef void* (*RwPluginObjectCopy)(void* dstObject, const void* srcObject, RwInt32 offsetInObject, RwInt32 sizeInObject);
typedef RwStream* (*RwPluginDataChunkReadCallBack)(RwStream* stream, RwInt32 binaryLength, void* object, RwInt32 offsetInObject, RwInt32 sizeInObject);
typedef RwStream* (*RwPluginDataChunkWriteCallBack)(RwStream* stream, RwInt32 binaryLength, const void* object, RwInt32 offsetInObject, RwInt32 sizeInObject);
typedef RwInt32 (*RwPluginDataChunkGetSizeCallBack)(const void* object, RwInt32 offsetInObject, RwInt32 sizeInObject);
typedef RwTexture* (*RwTextureCallBackRead)(const RwChar* name, const RwChar* maskName);
// rpworld.h (D3D9 all-in-one pipeline node), rwcore.h (D3D9 device)
typedef RwBool (*RxD3D9AllInOneInstanceCallBack)(void* object, RxD3D9ResEntryHeader* resEntryHeader, RwBool reinstance);
typedef RwBool (*RxD3D9AllInOneReinstanceCallBack)(void* object, RwResEntry* resEntry, RxD3D9AllInOneInstanceCallBack instanceCallback);
typedef void (*RxD3D9AllInOneRenderCallBack)(RwResEntry* repEntry, void* object, RwUInt8 type, RwUInt32 flags);
typedef void (*rwD3D9DeviceRestoreCallBack)(void);

enum RwFrustumTestResult { // rwcore.h
    rwSPHEREOUTSIDE = 0,
    rwSPHEREBOUNDARY = 1,
    rwSPHEREINSIDE = 2,
};

enum RpSkinType { // rpskin.h
    rpNASKINTYPE = 0,
    rpSKINTYPEGENERIC = 1,
    rpSKINTYPEMATFX = 2,
    rpSKINTYPETOON = 3,
};

enum RpHAnimHierarchyFlag { // rphanim.h
    rpHANIMHIERARCHYSUBHIERARCHY = 0x01,
    rpHANIMHIERARCHYNOMATRICES = 0x02,
    rpHANIMHIERARCHYUPDATEMODELLINGMATRICES = 0x1000,
    rpHANIMHIERARCHYUPDATELTMS = 0x2000,
    rpHANIMHIERARCHYLOCALSPACEMATRICES = 0x4000,
};

enum RpD3D9GeometryUsageFlag { // rpworld.h
    rpD3D9GEOMETRYUSAGE_DYNAMICPOSITIONS = 0x02,
    rpD3D9GEOMETRYUSAGE_DYNAMICNORMALS = 0x04,
    rpD3D9GEOMETRYUSAGE_DYNAMICPRELIT = 0x08,
    rpD3D9GEOMETRYUSAGE_DYNAMICTEXCOORDS = 0x10,
    rpD3D9GEOMETRYUSAGE_DYNAMICTEXCOORDSALL = 0x0ff0,
    rpD3D9GEOMETRYUSAGE_DYNAMICMASK = 0x0fff,
    rpD3D9GEOMETRYUSAGE_CREATETANGENTS = 0x10000,
};

// ---- memory (rwplcore.h: RwMalloc, RwFree ... are macros on the engine's function pointers in the SDK; the exe also has these thin functions)
void* RwMalloc(size_t size, RwUInt32 hint);                            // 0x778660
void RwFree(void* mem);                                                // 0x778680
void* RwRealloc(void* mem, size_t newSize, RwUInt32 hint);             // 0x778690
void* RwMallocAlign(RwUInt32 size, RwUInt32 align, RwUInt32 hint);     // 0x778710
void RwFreeAlign(void* mem);                                           // 0x778740
RwFreeList* RwFreeListCreate(RwInt32 entrySize, RwInt32 entriesPerBlock, RwInt32 alignment, RwUInt32 hint); // 0x8361d0 (the release build's 4-argument form)
RwBool RwFreeListDestroy(RwFreeList* freelist);                                                       // 0x8363d0 (the tree called it DestroyFreeList_4d5)

// ---- engine (rwplcore.h)
RwInt32 RwEngineGetNumSubSystems(void);                                                               // 0x827440
RwSubSystemInfo* RwEngineGetSubSystemInfo(RwSubSystemInfo* subSystemInfo, RwInt32 subSystemIndex);    // 0x827470
RwInt32 RwEngineGetCurrentSubSystem(void);                                                            // 0x8274a0
RwBool RwEngineSetSubSystem(RwInt32 subSystemIndex);                                                  // 0x8274d0
RwInt32 RwEngineGetNumVideoModes(void);                                                               // 0x827500 (the tree called it NumVideoModes)
RwVideoMode* RwEngineGetVideoModeInfo(RwVideoMode* modeinfo, RwInt32 modeIndex);                      // 0x827530
RwInt32 RwEngineGetCurrentVideoMode(void);                                                            // 0x827560
RwBool RwEngineSetVideoMode(RwInt32 modeIndex);                                                       // 0x827590
RwBool RwEngineStop(void);                                                                            // 0x827660
RwBool RwEngineStart(void);                                                                           // 0x8276b0
RwBool RwEngineClose(void);                                                                           // 0x827740
RwBool RwEngineOpen(RwEngineOpenParams* initParams);                                                  // 0x8277b0
RwBool RwEngineTerm(void);                                                                            // 0x827970
RwBool RwEngineInit(const RwMemoryFunctions* memFuncs, RwUInt32 initFlags, RwUInt32 resArenaSize);    // 0x8279b0

// ---- plugins (rwcore.h, rpworld.h)
RwInt32 RpAtomicRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB, RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB);   // 0x780590
RwInt32 RpClumpRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB, RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB);    // 0x7805c0
RwInt32 RpAtomicRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB, RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB); // 0x7805f0
RwInt32 RpClumpRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB, RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB);  // 0x780660
RwInt32 RpGeometryRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB, RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB); // 0x781560
RwInt32 RpGeometryRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB, RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB); // 0x781590
RwInt32 RpMaterialRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB, RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB); // 0x7823e0
RwInt32 RpMaterialRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB, RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB); // 0x782410
RwInt32 RwFrameRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB, RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB);    // 0x825a70
RwInt32 RwTexDictionaryRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB, RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB); // 0x828450
RwInt32 RwRasterRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB, RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB);   // 0x82f900
RwInt32 RwFrameRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB, RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB); // 0x83bdd0

// ---- streams (rwplcore.h)
RwStream* _rwStreamInitialize(RwStream* stream, RwBool rwOwned, RwStreamType type, RwStreamAccessType accessType, const void* pData); // 0x821020 (the tree called it RwStreamInitialize_409)
RwUInt32 RwStreamRead(RwStream* stream, void* buffer, RwUInt32 length);           // 0x8211e0
RwStream* RwStreamWrite(RwStream* stream, const void* buffer, RwUInt32 length);   // 0x821340
RwStream* RwStreamSkip(RwStream* stream, RwUInt32 offset);                        // 0x821510
RwBool RwStreamClose(RwStream* stream, void* pData);                              // 0x821630
RwStream* RwStreamOpen(RwStreamType type, RwStreamAccessType accessType, const void* pData); // 0x821700
RwStream* _rwStreamWriteVersionedChunkHeader(RwStream* stream, RwInt32 type, RwInt32 size, RwUInt32 version, RwUInt32 buildNum); // 0x821a80 (the SDK's RwStreamWriteChunkHeader macro; the tree called it RwStreamWriteChunkHeader_4d7)
RwBool RwStreamFindChunk(RwStream* stream, RwUInt32 type, RwUInt32* lengthOut, RwUInt32* versionOut); // 0x821ae0
RwStream* RwStreamReadChunkHeaderInfo(RwStream* stream, RwChunkHeaderInfo* chunkHeaderInfo);          // 0x821da0

// ---- vectors (rwplcore.h)
RwReal RwV3dNormalize(RwV3d* out, const RwV3d* in);                                                // 0x8221c0
RwReal RwV3dLength(const RwV3d* in);                                                               // 0x8222d0
RwV3d* RwV3dTransformPoint(RwV3d* pointOut, const RwV3d* pointIn, const RwMatrix* matrix);         // 0x822570
RwV3d* RwV3dTransformPoints(RwV3d* pointsOut, const RwV3d* pointsIn, RwInt32 numPoints, const RwMatrix* matrix); // 0x8225a0
RwV3d* RwV3dTransformVector(RwV3d* vectorOut, const RwV3d* vectorIn, const RwMatrix* matrix);      // 0x8225d0
RwV3d* RwV3dTransformVectors(RwV3d* vectorsOut, const RwV3d* vectorsIn, RwInt32 numPoints, const RwMatrix* matrix); // 0x822600

// ---- matrices (rwcore.h)
RwMatrix* RwMatrixUpdate(RwMatrix* matrix);                                                        // 0x8260c0
RwMatrix* RwMatrixMultiply(RwMatrix* matrixOut, const RwMatrix* matrixIn1, const RwMatrix* matrixIn2); // 0x8260d0
RwMatrix* RwMatrixRotate(RwMatrix* matrix, const RwV3d* axis, RwReal angle, RwOpCombineType combineOp); // 0x8267f0
RwMatrix* RwMatrixInvert(RwMatrix* matrixOut, const RwMatrix* matrixIn);                           // 0x826890
RwMatrix* RwMatrixScale(RwMatrix* matrix, const RwV3d* scale, RwOpCombineType combineOp);          // 0x826ae0
RwMatrix* RwMatrixTranslate(RwMatrix* matrix, const RwV3d* translation, RwOpCombineType combineOp); // 0x826c70
RwMatrix* RwMatrixTransform(RwMatrix* matrix, const RwMatrix* transform, RwOpCombineType combineOp); // 0x826dc0
RwBool RwMatrixDestroy(RwMatrix* mpMat);                                                           // 0x827260
RwMatrix* RwMatrixCreate(void);                                                                    // 0x827290

// ---- frames (rwcore.h)
RwFrame* RwFrameCloneHierarchy(RwFrame* root);                                                     // 0x8247c0
RwFrame* RwFrameCreate(void);                                                                      // 0x824c20
RwBool RwFrameDestroy(RwFrame* frame);                                                             // 0x824db0
RwFrame* RwFrameUpdateObjects(RwFrame* frame);                                                     // 0x825120
RwMatrix* RwFrameGetLTM(RwFrame* frame);                                                           // 0x8251a0
RwFrame* RwFrameAddChild(RwFrame* parent, RwFrame* child);                                         // 0x825310
RwFrame* RwFrameRemoveChild(RwFrame* child);                                                       // 0x8254e0
RwFrame* RwFrameForAllChildren(RwFrame* frame, RwFrameCallBack callBack, void* data);              // 0x8255d0
RwFrame* RwFrameTranslate(RwFrame* frame, const RwV3d* v, RwOpCombineType combine);                // 0x825640
RwFrame* RwFrameScale(RwFrame* frame, const RwV3d* v, RwOpCombineType combine);                    // 0x8256e0
RwFrame* RwFrameTransform(RwFrame* frame, const RwMatrix* m, RwOpCombineType combine);             // 0x825780
RwFrame* RwFrameRotate(RwFrame* frame, const RwV3d* axis, RwReal angle, RwOpCombineType combine);  // 0x825820
RwFrame* RwFrameSetIdentity(RwFrame* frame);                                                       // 0x8258c0
RwFrame* RwFrameOrthoNormalize(RwFrame* frame);                                                    // 0x825980
RwFrame* RwFrameForAllObjects(RwFrame* frame, RwObjectCallBack callBack, void* data);              // 0x825a10
void _rwObjectHasFrameSetFrame(void* object, RwFrame* frame);                                       // 0x839740 (the tree called it RwObjectSetFrame)
rwFrameList* _rwFrameListDeinitialize(rwFrameList* frameList);                                     // 0x83bf70
rwFrameList* _rwFrameListStreamRead(RwStream* stream, rwFrameList* fl);                             // 0x83c1c0

// ---- cameras (rwcore.h)
RwCamera* RwCameraEndUpdate(RwCamera* camera);                                                     // 0x822990
RwCamera* RwCameraBeginUpdate(RwCamera* camera);                                                   // 0x8229a0
RwCamera* RwCameraSetNearClipPlane(RwCamera* camera, RwReal nearClip);                             // 0x8229e0
RwCamera* RwCameraSetFarClipPlane(RwCamera* camera, RwReal farClip);                               // 0x822ab0
RwFrustumTestResult RwCameraFrustumTestSphere(const RwCamera* camera, const RwSphere* sphere);      // 0x822ae0 (the tree called it TestVehicleSphere_767)
RwCamera* RwCameraClear(RwCamera* camera, RwRGBA* colour, RwInt32 clearMode);                      // 0x822b50
RwCamera* RwCameraShowRaster(RwCamera* camera, void* pDev, RwUInt32 flags);                        // 0x822b80
RwCamera* RwCameraSetProjection(RwCamera* camera, RwCameraProjection projection);                  // 0x822bb0
RwCamera* RwCameraSetViewWindow(RwCamera* camera, const RwV2d* viewWindow);                        // 0x822c20
RwBool RwCameraDestroy(RwCamera* camera);                                                          // 0x822cc0 (the tree called it DestroyCamera)
RwCamera* RwCameraCreate(void);                                                                    // 0x822d00

// ---- immediate mode (rwcore.h)
RwBool RwIm2DRenderLine(RwIm2DVertex* vertices, RwInt32 numVertices, RwInt32 vert1, RwInt32 vert2); // 0x761d30
void* RwIm3DTransform(RwIm3DVertex* pVerts, RwUInt32 numVerts, RwMatrix* ltm, RwUInt32 flags);     // 0x823c60
RwBool RwIm3DEnd(void);                                                                            // 0x823d30
RwBool RwIm3DRenderIndexedPrimitive(RwPrimitiveType primType, RwImVertexIndex* indices, RwInt32 numIndices); // 0x823d60
RwBool RwIm3DRenderPrimitive(RwPrimitiveType primType);                                            // 0x823ec0
RwBool RwIm3DRenderLine(RwInt32 vert1, RwInt32 vert2);                                             // 0x824110

// ---- textures, rasters, images (rwcore.h)
RwBool RwTextureSetFindCallBack(RwTextureCallBackFind callBack);                                   // 0x827d10
RwTextureCallBackFind RwTextureGetFindCallBack(void);                                              // 0x827d30
RwBool RwTextureSetReadCallBack(RwTextureCallBackRead callBack);                                   // 0x827d40
RwBool RwTextureSetMipmapping(RwBool enable);                                                      // 0x827d70 (the tree called it SetMipmapping)
RwBool RwTextureSetAutoMipmapping(RwBool enable);                                                  // 0x827da0
RwTexture* RwTextureSetRaster(RwTexture* texture, RwRaster* raster);                               // 0x827e10
RwTexDictionary* RwTexDictionaryCreate(void);                                                      // 0x827e40
RwBool RwTexDictionaryDestroy(RwTexDictionary* dict);                                              // 0x827ee0
const RwTexDictionary* RwTexDictionaryForAllTextures(const RwTexDictionary* dict, RwTextureCallBack fpCallBack, void* pData); // 0x827f70
RwTexture* RwTextureCreate(RwRaster* raster);                                                      // 0x828000
RwBool RwTextureDestroy(RwTexture* texture);                                                       // 0x828060
RwTexture* RwTextureSetName(RwTexture* texture, const RwChar* name);                               // 0x8280e0
RwTexture* RwTextureSetMaskName(RwTexture* texture, const RwChar* maskName);                       // 0x828150
RwTexture* RwTexDictionaryAddTexture(RwTexDictionary* dict, RwTexture* texture);                   // 0x8281c0
RwTexture* RwTexDictionaryRemoveTexture(RwTexture* texture);                                       // 0x828200 (the tree called it RwTexDictionaryRemove)
RwTexture* RwTexDictionaryFindNamedTexture(RwTexDictionary* dict, const RwChar* name);             // 0x828230
RwTexDictionary* RwTexDictionarySetCurrent(RwTexDictionary* dict);                                 // 0x8282b0
RwTexDictionary* RwTexDictionaryGetCurrent(void);                                                  // 0x8282d0
RwTexture* RwTextureRead(const RwChar* name, const RwChar* maskName);                              // 0x828300
RwBool RwTextureRasterGenerateMipmaps(RwRaster* raster, RwImage* image);                           // 0x828510
RwBool RwD3D9CreateVertexBuffer(RwUInt32 stride, RwUInt32 size, void** vertexBuffer, RwUInt32* offset); // 0x829d40
void RwD3D9DestroyVertexBuffer(RwUInt32 stride, RwUInt32 size, void* vertexBuffer, RwUInt32 offset); // 0x829ee0
void RwD3D9DynamicVertexBufferDestroy(void* vertexBuffer);                                         // 0x82a320
RwUInt32 RwD3D9EngineGetMaxMultiSamplingLevels(void);                                              // 0x82cd30 (the tree called it MaxMultisampleLevel_82cd30)
void RwD3D9EngineSetMultiSamplingLevels(RwUInt32 numLevels);                                       // 0x82cd40
void RwD3D9EngineSetRefreshRate(RwUInt32 refreshRate);                                             // 0x82cdd0
RwBool RwD3D9ChangeVideoMode(RwInt32 modeIndex);                                                   // 0x82ce90
RwBool RwD3D9ChangeMultiSamplingLevels(RwUInt32 numLevels);                                        // 0x82d2e0 (the tree called it SetMultisampleLevel_82d2e0)
RwBool RwD3D9DeviceSupportsDXTTexture(void);                                                       // 0x82e480
void RwD3D9SetStencilClear(RwUInt32 stencilClear);                                                 // 0x82e580 (the tree called it Rw_82e580)
void* RwD3D9GetCurrentD3DDevice(void);                                                             // 0x82e5a0 (an IDirect3DDevice9*)
RwBool RwD3D9SetRenderTarget(RwUInt32 index, RwRaster* raster);                                    // 0x82e6e0 (the tree called it SetRenderTargetRaster_82e6e0)
void _rwD3D9SetVertexDeclaration(void* vertexDeclaration);                                         // 0x82e7c0
void _rwD3D9SetVertexShader(void* shader);                                                         // 0x82e800
void _rwD3D9SetPixelShader(void* shader);                                                          // 0x82e840
void _rwD3D9SetStreams(const RxD3D9VertexStream* streams, RwBool useOffsets);                      // 0x82e8e0
void _rwD3D9SetIndices(void* indexBuffer);                                                         // 0x82ea10
void _rwD3D9DrawIndexedPrimitive(RwUInt32 primitiveType, RwInt32 baseVertexIndex, RwUInt32 minIndex, RwUInt32 numVertices, RwUInt32 startIndex, RwUInt32 primitiveCount); // 0x82eb70
void _rwD3D9DrawPrimitive(RwUInt32 primitiveType, RwUInt32 startVertex, RwUInt32 primitiveCount); // 0x82ebb0
RwBool RwD3D9SetTransform(RwUInt32 state, const void* matrix);                                     // 0x82ebe0
RwBool RwD3D9SetLight(RwInt32 index, const void* light);                                           // 0x82eeb0
RwBool RwD3D9EnableLight(RwInt32 index, RwBool enable);                                            // 0x82f0b0
RwBool RwD3D9CreateVertexDeclaration(const void* elements, void** vertexdeclaration);              // 0x82f280
void RwD3D9DeleteVertexDeclaration(void* vertexdeclaration);                                       // 0x82f460
const void* RwD3D9GetCaps(void);                                                                   // 0x82f570 (a D3DCAPS9*)
void _rwD3D9DeviceSetRestoreCallback(rwD3D9DeviceRestoreCallBack callback);                        // 0x82f670
rwD3D9DeviceRestoreCallBack _rwD3D9DeviceGetRestoreCallback(void);                                 // 0x82f680
RwRaster* RwRasterUnlock(RwRaster* raster);                                                        // 0x82f710
RwRaster* RwRasterRenderFast(RwRaster* raster, RwInt32 x, RwInt32 y);                              // 0x82f7a0
RwRaster* RwRasterUnlockPalette(RwRaster* raster);                                                 // 0x82f840
RwBool RwRasterDestroy(RwRaster* raster);                                                          // 0x82f870 (the tree called it RasterDestroy)
RwRaster* RwRasterPushContext(RwRaster* raster);                                                   // 0x82f8b0
RwUInt8* RwRasterLockPalette(RwRaster* raster, RwInt32 lockMode);                                  // 0x82f930
RwRaster* RwRasterPopContext(void);                                                                // 0x82f960
RwInt32 RwRasterGetNumLevels(RwRaster* raster);                                                    // 0x82f9b0
RwRaster* RwRasterCreate(RwInt32 width, RwInt32 height, RwInt32 depth, RwInt32 flags);             // 0x82fa80
RwUInt8* RwRasterLock(RwRaster* raster, RwUInt8 level, RwInt32 lockMode);                          // 0x82fb20
void RwD3D9SetRenderState(RwUInt32 state, RwUInt32 value);                                        // 0x830b20 (the tree called it SetRenderState)
RwBool RwD3D9SetTransformWorld(const RwMatrix* matrix);                                                // 0x82ed70
RwBool RwD3D9DynamicVertexBufferCreate(RwUInt32 size, void** vertexBuffer);                               // 0x82a240
RwBool Func_8329e0(void);                                                                              // 0x8329e0 no SDK name: returns the cached alpha-blend enable state (0xd26028, written by 0x8328f0)
void _rwD3D9EnableClippingIfNeeded(void* object, RwUInt32 type);                                       // 0x78b580 (rpworld.h; the tree called it Func_78b580)
void RwD3D9GetRenderState(RwUInt32 state, void* value);                                            // 0x830b70
void RwD3D9SetTextureStageState(RwUInt32 stage, RwUInt32 type, RwUInt32 value);                    // 0x830b90
RwBool RwD3D9SetMaterial(const void* material);                                                    // 0x830c80
RwBool RwD3D9SetSurfaceProperties(const RwSurfaceProperties* surfaceProps, const RwRGBA* color, RwUInt32 flags); // 0x830d20
RwBool RwD3D9SetTexture(RwTexture* texture, RwUInt32 stage);                                       // 0x8326c0
RwImage* RwImageCreate(RwInt32 width, RwInt32 height, RwInt32 depth);                              // 0x836f30
RwBool RwImageDestroy(RwImage* image);                                                             // 0x836f90
RwImage* RwImageAllocatePixels(RwImage* image);                                                    // 0x836ff0
RwImage* RwImageMakeMask(RwImage* image);                                                          // 0x837270
const RwChar* RwImageSetPath(const RwChar* path);                                                  // 0x8376f0
RwUInt32 RwRGBAToPixel(RwRGBA* rgbIn, RwInt32 rasterFormat);                                       // 0x837f90
RwFileFunctions* RwOsGetFileInterface(void);                                                       // 0x838980
RwImage* RwImageSetFromRaster(RwImage* image, RwRaster* raster);                                   // 0x838aa0
RwRaster* RwRasterSetFromImage(RwRaster* raster, RwImage* image);                                  // 0x838ae0
RwImage* RwImageFindRasterFormat(RwImage* ipImage, RwInt32 nRasterType, RwInt32* npWidth, RwInt32* npHeight, RwInt32* npDepth, RwInt32* npFormat); // 0x838b10
const RwTexDictionary* RwTexDictionaryStreamWrite(const RwTexDictionary* texDict, RwStream* stream); // 0x839240 (the tree called it CastBulkCall_839240)
RxPipeline* RxPipelineCreate(void);                                                                // 0x83a000
void _rxPipelineDestroy(RxPipeline* Pipeline);                                                     // 0x83a070
RxPipeline* RxLockedPipeUnlock(RxLockedPipe* pipeline);                                            // 0x83a790
RxLockedPipe* RxPipelineLock(RxPipeline* pipeline);                                                // 0x83b1e0
RxPipelineNode* RxPipelineFindNodeByName(RxPipeline* pipeline, const RwChar* name, RxPipelineNode* start, RwInt32* nodeIndex); // 0x83b380
RxLockedPipe* RxLockedPipeAddFragment(RxLockedPipe* pipeline, RwUInt32* firstIndex, RxNodeDefinition* nodeDef0, ...); // 0x83b430 (a NULL-terminated list of node definitions)

// ---- rpworld.h: atomics, clumps, geometry, materials, lights, worlds
RwInt8 RpAnisotGetMaxSupportedMaxAnisotropy(void);                                                 // 0x77d710
RwTexture* RpAnisotTextureSetMaxAnisotropy(RwTexture* tex, RwInt8 val);                            // 0x77d720
RwInt8 RpAnisotTextureGetMaxAnisotropy(RwTexture* tex);                                            // 0x77d740
RwBool RpAnisotPluginAttach(void);                                                                 // 0x77d760
RpAtomic* AtomicDefaultRenderCallBack(RpAtomic* atomic);                                           // 0x77d9b0 (the tree called it AtomicDefaultRenderCB)
void _rpAtomicResyncInterpolatedSphere(RpAtomic* atomic);                                         // 0x77d9e0 (the tree called it RpAtomicResyncSphere)
RwInt32 RpClumpGetNumAtomics(RpClump* clump);                                                      // 0x77e0d0
RpClump* RpClumpRender(RpClump* clump);                                                            // 0x77e310
RpClump* RpClumpForAllAtomics(RpClump* clump, RpAtomicCallBack callback, void* data);              // 0x77e360
RpAtomic* RpAtomicCreate(void);                                                                    // 0x77e440
RpAtomic* RpAtomicSetGeometry(RpAtomic* atomic, RpGeometry* geometry, RwUInt32 flags);             // 0x77e530
RwBool RpAtomicDestroy(RpAtomic* atomic);                                                          // 0x77e5b0
RpAtomic* RpAtomicClone(RpAtomic* atomic);                                                         // 0x77e650
RpClump* RpClumpClone(RpClump* clump);                                                             // 0x77e760
RpClump* RpClumpCreate(void);                                                                      // 0x77ea80
RwBool RpClumpDestroy(RpClump* clump);                                                             // 0x77eb00
RpClump* RpClumpAddAtomic(RpClump* clump, RpAtomic* atomic);                                       // 0x77ec80
RpClump* RpClumpRemoveAtomic(RpClump* clump, RpAtomic* atomic);                                    // 0x77ecb0
RpClump* RpClumpStreamWrite(RpClump* clump, RwStream* stream);                                     // 0x77f200
RpClump* RpClumpStreamRead(RwStream* stream);                                                      // 0x77fc10
RpAtomic* RpAtomicSetFrame(RpAtomic* atomic, RwFrame* frame);                                      // 0x780710
RwBool RpAtomicInstance(RpAtomic* atomic);                                                         // 0x780730
const RpMorphTarget* RpMorphTargetCalcBoundingSphere(const RpMorphTarget* morphTarget, RwSphere* boundingSphere); // 0x7809f0 (the tree called it RpMorphTargetCalcSphere)
const RpGeometry* RpGeometryTriangleSetVertexIndices(const RpGeometry* geometry, RpTriangle* triangle, RwUInt16 vert1, RwUInt16 vert2, RwUInt16 vert3); // 0x780e80 (the tree called it RpTriangleSetIndices)
RpGeometry* RpGeometryTriangleSetMaterial(RpGeometry* geometry, RpTriangle* triangle, RpMaterial* material); // 0x780eb0 (the tree called it RpTriangleSetMaterial)
RpMaterial* RpGeometryTriangleGetMaterial(const RpGeometry* geometry, const RpTriangle* triangle); // 0x780f50
RpGeometry* RpGeometryForAllMaterials(RpGeometry* geometry, RpMaterialCallBack fpCallBack, void* data); // 0x780f80
RpGeometry* RpGeometryLock(RpGeometry* geometry, RwInt32 lockMode);                                // 0x780fc0
RpGeometry* RpGeometryUnlock(RpGeometry* geometry);                                                // 0x780ff0
RpGeometry* RpGeometryCreate(RwInt32 numVert, RwInt32 numTriangles, RwUInt32 format);              // 0x781280
RwBool RpGeometryDestroy(RpGeometry* geometry);                                                    // 0x7814b0
RpGeometry* RpGeometryStreamRead(RwStream* stream);                                                // 0x781980
RpMaterial* RpMaterialCreate(void);                                                                // 0x782180
RwBool RpMaterialDestroy(RpMaterial* material);                                                    // 0x782210
RpMaterial* RpMaterialSetTexture(RpMaterial* material, RwTexture* texture);                        // 0x7823b0
RpMaterialList* _rpMaterialListDeinitialize(RpMaterialList* matList);                              // 0x782940 (the tree called it RpMaterialListDeinitialize)
RwInt32 _rpMaterialListAppendMaterial(RpMaterialList* matList, RpMaterial* material);              // 0x782b40 (the tree called it RpMaterialListAppendMaterial)
RwInt32 _rpMaterialListFindMaterialIndex(const RpMaterialList* matList, const RpMaterial* material); // 0x782c10 (the tree called it FindGeometryMaterialIndex_761)
void _rpD3D9RemoveDynamicGeometry(RpGeometry* geometry);                                           // 0x7831d0
RwBool RpWorldDestroy(RpWorld* world);                                                             // 0x783e00 (the tree called it DestroyWorld_54b)
RpWorld* RpWorldCreate(RwBBox* boundingBox);                                                       // 0x783f50
RwBool RpWorldPluginAttach(void);                                                                  // 0x784590
RpWorld* RpWorldAddCamera(RpWorld* world, RwCamera* camera);                                       // 0x785710
RpWorld* RpWorldRemoveCamera(RpWorld* world, RwCamera* camera);                                    // 0x785740 (the tree called it RemoveWorldCamera_54b)
RpWorld* RpWorldAddLight(RpWorld* world, RpLight* light);                                          // 0x786100
RpWorld* RpWorldRemoveLight(RpWorld* world, RpLight* light);                                       // 0x786150 (the tree called it RemoveLightFromWorld_762)
RpLight* RpLightSetRadius(RpLight* light, RwReal radius);                                          // 0x786260
RpLight* RpLightSetColor(RpLight* light, const RwRGBAReal* color);                                 // 0x786280
RwBool RpLightDestroy(RpLight* light);                                                             // 0x7868c0 (the tree called it DestroyLight)
RpLight* RpLightCreate(RwInt32 type);                                                              // 0x786900
RwUInt32 _rpD3D9VertexDeclarationInstV3d(RwUInt32 type, RwUInt8* mem, const RwV3d* src, RwInt32 numVerts, RwUInt32 stride); // 0x7872c0
RwUInt32 _rpD3D9VertexDeclarationInstV2d(RwUInt32 type, RwUInt8* mem, const RwV2d* src, RwInt32 numVerts, RwUInt32 stride); // 0x788cd0
RwBool _rpD3D9VertexDeclarationInstColor(RwUInt8* mem, const RwRGBA* color, RwInt32 numVerts, RwUInt32 stride); // 0x7892d0
RwBool _rwD3D9LightDirectionalEnable(RpLight* light);                                              // 0x78aa50
void _rwD3D9LightsEnable(RwBool enable, RwUInt32 type);                                            // 0x78adf0
void RxD3D9AllInOneSetInstanceCallBack(RxPipelineNode* node, RxD3D9AllInOneInstanceCallBack callback); // 0x78bb70
RxD3D9AllInOneInstanceCallBack RxD3D9AllInOneGetInstanceCallBack(RxPipelineNode* node);            // 0x78bb80
void RxD3D9AllInOneSetReinstanceCallBack(RxPipelineNode* node, RxD3D9AllInOneReinstanceCallBack callback); // 0x78bb90
RxD3D9AllInOneReinstanceCallBack RxD3D9AllInOneGetReinstanceCallBack(RxPipelineNode* node);        // 0x78bba0
void RxD3D9AllInOneSetRenderCallBack(RxPipelineNode* node, RxD3D9AllInOneRenderCallBack callback); // 0x78bbd0
RxNodeDefinition* RxNodeDefinitionGetD3D9AtomicAllInOne(void);                                     // 0x78cad0
void RpD3D9GeometrySetUsageFlags(RpGeometry* geometry, RpD3D9GeometryUsageFlag flags);             // 0x78d0b0 (the tree called it RpGeometryLockUnlock_5f)
RpMatFXMaterialFlags RpMatFXMaterialGetEffects(const RpMaterial* material);                        // 0x846970
RwBool RpMatFXPluginAttach(void);                                                                  // 0x8452d0
RwBool RpMatFXAtomicQueryEffects(RpAtomic* atomic);                                                // 0x846460
RpMaterial* RpMatFXMaterialSetEffects(RpMaterial* material, RpMatFXMaterialFlags flags);           // 0x8464b0
RpMaterial* RpMatFXMaterialSetEnvMapFrame(RpMaterial* material, RwFrame* frame);                   // 0x846de0
RpMaterial* RpMatFXMaterialSetEnvMapCoefficient(RpMaterial* material, RwReal coef);                // 0x846eb0

// ---- rphanim.h, rpskin.h
RwBool RpHAnimPluginAttach(void);                                                                  // 0x7f8e00
RpHAnimHierarchy* RpHAnimHierarchyCreateFromHierarchy(RpHAnimHierarchy* hierarchy, RpHAnimHierarchyFlag flags, RwInt32 maxInterpKeyFrameSize); // 0x7f96d0
RwMatrix* RpHAnimHierarchyGetMatrixArray(RpHAnimHierarchy* hierarchy);                             // 0x7f9920
RwBool RpHAnimFrameSetHierarchy(RwFrame* frame, RpHAnimHierarchy* hierarchy);                       // 0x7f9930
RpHAnimHierarchy* RpHAnimFrameGetHierarchy(RwFrame* frame);                                        // 0x7f9960
RwInt32 RpHAnimIDGetIndex(RpHAnimHierarchy* hierarchy, RwInt32 ID);                                // 0x7f99a0
RwBool RpHAnimHierarchyUpdateMatrices(RpHAnimHierarchy* hierarchy);                                // 0x7f99d0
void RpHAnimKeyFrameBlend(void* voidOut, void* voidIn1, void* voidIn2, RwReal alpha);            // 0x7fa8c0
RtAnimAnimation* RpHAnimKeyFrameStreamRead(RwStream* stream, RtAnimAnimation* animation);         // 0x7facc0
RwBool RpHAnimKeyFrameStreamWrite(const RtAnimAnimation* animation, RwStream* stream);            // 0x7fad40
RwInt32 RpHAnimKeyFrameStreamGetSize(const RtAnimAnimation* animation);                           // 0x7fadb0
void RpHAnimKeyFrameMulRecip(void* voidFrame, void* voidStart);                                    // 0x7fadc0
void RpHAnimKeyFrameAdd(void* voidOut, void* voidIn1, void* voidIn2);                              // 0x7faf20
RwBool RpSkinPluginAttach(void);                                                                   // 0x7fb030
RpAtomic* RpSkinAtomicSetHAnimHierarchy(RpAtomic* atomic, RpHAnimHierarchy* hierarchy);            // 0x7fbd30
RpHAnimHierarchy* RpSkinAtomicGetHAnimHierarchy(const RpAtomic* atomic);                           // 0x7fbd50
RpSkin* RpSkinGeometryGetSkin(RpGeometry* geometry);                                               // 0x7fbd60
RpGeometry* RpSkinGeometrySetSkin(RpGeometry* geometry, RpSkin* skin);                            // 0x7fbd70
RpSkin* RpSkinCreate(RwUInt32 numVertices, RwUInt32 numBones, RwMatrixWeights* vertexWeights, RwUInt32* vertexIndices, RwMatrix* inverseMatrices); // 0x7fbdc0
RwUInt32 RpSkinGetNumBones(RpSkin* skin);                                                          // 0x7fbff0
RwMatrixWeights* RpSkinGetVertexBoneWeights(RpSkin* skin);                                         // 0x7fc000
const RwUInt32* RpSkinGetVertexBoneIndices(RpSkin* skin);                                         // 0x7fc010
const RwMatrix* RpSkinGetSkinToBoneMatrices(RpSkin* skin);                                         // 0x7fc020
RpAtomic* RpSkinAtomicSetType(RpAtomic* atomic, RpSkinType type);                                  // 0x7fc040
RwBool RpUVAnimPluginAttach(void);                                                                 // 0x800150
RpMaterial* RpMaterialUVAnimApplyUpdate(RpMaterial* material);                                     // 0x800920
RpMaterial* RpMaterialUVAnimAddAnimTime(RpMaterial* material, RwReal deltaTime);                   // 0x800cc0
RwBool RpMaterialUVAnimExists(const RpMaterial* material);                                         // 0x800d40

// ---- rtanim.h, rtdict.h, rtbmp.h, rtquat.h
RwBool RtAnimInitialize(void);                                                                     // 0x8014b0
RwBool RtAnimRegisterInterpolationScheme(RtAnimInterpolatorInfo* interpolatorInfo);               // 0x801550
RtAnimAnimation* RtAnimAnimationCreate(RwInt32 typeID, RwInt32 numFrames, RwInt32 flags, RwReal duration); // 0x801650
RwBool RtAnimAnimationDestroy(RtAnimAnimation* animation);                                         // 0x801720
RwBool RtAnimInterpolatorSetCurrentAnim(RtAnimInterpolator* animI, RtAnimAnimation* anim);         // 0x801db0
RwImage* RtBMPImageRead(const RwChar* imageName);                                                  // 0x802770
RwImage* RtBMPImageWrite(RwImage* image, const RwChar* imageName);                                 // 0x8031a0
RtDictSchema* RtDictSchemaSetCurrentDict(RtDictSchema* schema, RtDict* dict);                      // 0x803700
RwBool RtDictDestroy(RtDict* dictionary);                                                          // 0x803940
RtDict* RtDictSchemaStreamReadDict(RtDictSchema* schema, RwStream* stream);                        // 0x803a50
extern "C" RtDictSchema _rpUVAnimDictSchema;                                                         // 0x956690 (rpuvanim.h, RpUVAnimGetDictSchema(); RenderWare library data, defined by the library)
RwImage* RtPNGImageWrite(RwImage* image, const RwChar* imageName);                                 // 0x803e10
RwBool RtQuatConvertFromMatrix(RtQuat* qpQuat, const RwMatrix* mpMatrix);                          // 0x81fdd0
RtQuat* RtQuatRotate(RtQuat* quat, const RwV3d* axis, RwReal angle, RwOpCombineType combineOp);   // 0x81ffd0 (the tree called it RwFrameRotate_81ffd0)
RwV3d* RtQuatTransformVectors(RwV3d* vectorsOut, const RwV3d* vectorsIn, const RwInt32 numPoints, const RtQuat* quat); // 0x8203c0
void RtQuatSetupSlerpCache(RtQuat* qpFrom, RtQuat* qpTo, RtQuatSlerpCache* sCache);                // 0x820a30
