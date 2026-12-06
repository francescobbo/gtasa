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
struct RwRGBAReal;
struct RwSphere;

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

// ---- memory (rwplcore.h: RwMalloc, RwFree ... are macros on the engine's function pointers in the SDK; the exe also has these thin functions)
void* RwMalloc(size_t size, RwUInt32 hint);                            // 0x778660
void RwFree(void* mem);                                                // 0x778680
void* RwRealloc(void* mem, size_t newSize, RwUInt32 hint);             // 0x778690 (the tree called it RwRealloc_fx1)
void* RwMallocAlign(RwUInt32 size, RwUInt32 align, RwUInt32 hint);     // 0x778710
void RwFreeAlign(void* mem);                                           // 0x778740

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
RwFrame* RwFrameTransform(RwFrame* frame, const RwMatrix* m, RwOpCombineType combine);             // 0x825780
RwFrame* RwFrameRotate(RwFrame* frame, const RwV3d* axis, RwReal angle, RwOpCombineType combine);  // 0x825820
RwFrame* RwFrameSetIdentity(RwFrame* frame);                                                       // 0x8258c0
RwFrame* RwFrameOrthoNormalize(RwFrame* frame);                                                    // 0x825980
RwFrame* RwFrameForAllObjects(RwFrame* frame, RwObjectCallBack callBack, void* data);              // 0x825a10
void RwObjectSetFrame(void* object, RwFrame* frame);                                               // 0x839740 (SDK: RwObjectHasFrameSetFrame; the tree's name and void result kept)

// ---- cameras (rwcore.h)
RwCamera* RwCameraEndUpdate(RwCamera* camera);                                                     // 0x822990
RwCamera* RwCameraBeginUpdate(RwCamera* camera);                                                   // 0x8229a0
RwCamera* RwCameraSetNearClipPlane(RwCamera* camera, RwReal nearClip);                             // 0x8229e0
RwCamera* RwCameraSetFarClipPlane(RwCamera* camera, RwReal farClip);                               // 0x822ab0
RwCamera* RwCameraClear(RwCamera* camera, RwRGBA* colour, RwInt32 clearMode);                      // 0x822b50
RwCamera* RwCameraSetProjection(RwCamera* camera, RwCameraProjection projection);                  // 0x822bb0
RwCamera* RwCameraSetViewWindow(RwCamera* camera, const RwV2d* viewWindow);                        // 0x822c20
RwCamera* RwCameraCreate(void);                                                                    // 0x822d00

// ---- immediate mode (rwcore.h)
RwBool RwIm2DRenderLine(RwIm2DVertex* vertices, RwInt32 numVertices, RwInt32 vert1, RwInt32 vert2); // 0x761d30
void* RwIm3DTransform(RwIm3DVertex* pVerts, RwUInt32 numVerts, RwMatrix* ltm, RwUInt32 flags);     // 0x823c60
RwBool RwIm3DEnd(void);                                                                            // 0x823d30
RwBool RwIm3DRenderIndexedPrimitive(RwPrimitiveType primType, RwImVertexIndex* indices, RwInt32 numIndices); // 0x823d60
RwBool RwIm3DRenderPrimitive(RwPrimitiveType primType);                                            // 0x823ec0
RwBool RwIm3DRenderLine(RwInt32 vert1, RwInt32 vert2);                                             // 0x824110

// ---- textures, rasters, images (rwcore.h)
RwTextureCallBackFind RwTextureGetFindCallBack(void);                                              // 0x827d30
RwTexture* RwTextureSetRaster(RwTexture* texture, RwRaster* raster);                               // 0x827e10
RwTexDictionary* RwTexDictionaryCreate(void);                                                      // 0x827e40
RwBool RwTexDictionaryDestroy(RwTexDictionary* dict);                                              // 0x827ee0
const RwTexDictionary* RwTexDictionaryForAllTextures(const RwTexDictionary* dict, RwTextureCallBack fpCallBack, void* pData); // 0x827f70
RwTexture* RwTextureCreate(RwRaster* raster);                                                      // 0x828000
RwBool RwTextureDestroy(RwTexture* texture);                                                       // 0x828060
RwTexture* RwTextureSetName(RwTexture* texture, const RwChar* name);                               // 0x8280e0
RwTexture* RwTexDictionaryAddTexture(RwTexDictionary* dict, RwTexture* texture);                   // 0x8281c0
RwTexture* RwTexDictionaryRemoveTexture(RwTexture* texture);                                       // 0x828200 (the tree called it RwTexDictionaryRemove)
RwTexture* RwTexDictionaryFindNamedTexture(RwTexDictionary* dict, const RwChar* name);             // 0x828230
RwTexDictionary* RwTexDictionarySetCurrent(RwTexDictionary* dict);                                 // 0x8282b0
RwTexDictionary* RwTexDictionaryGetCurrent(void);                                                  // 0x8282d0
RwTexture* RwTextureRead(const RwChar* name, const RwChar* maskName);                              // 0x828300
RwRaster* RwRasterUnlock(RwRaster* raster);                                                        // 0x82f710
RwRaster* RwRasterRenderFast(RwRaster* raster, RwInt32 x, RwInt32 y);                              // 0x82f7a0
RwRaster* RwRasterUnlockPalette(RwRaster* raster);                                                 // 0x82f840
RwRaster* RwRasterPushContext(RwRaster* raster);                                                   // 0x82f8b0
RwUInt8* RwRasterLockPalette(RwRaster* raster, RwInt32 lockMode);                                  // 0x82f930
RwRaster* RwRasterPopContext(void);                                                                // 0x82f960
RwInt32 RwRasterGetNumLevels(RwRaster* raster);                                                    // 0x82f9b0
RwRaster* RwRasterCreate(RwInt32 width, RwInt32 height, RwInt32 depth, RwInt32 flags);             // 0x82fa80
RwUInt8* RwRasterLock(RwRaster* raster, RwUInt8 level, RwInt32 lockMode);                          // 0x82fb20
RwImage* RwImageCreate(RwInt32 width, RwInt32 height, RwInt32 depth);                              // 0x836f30
RwBool RwImageDestroy(RwImage* image);                                                             // 0x836f90
RwImage* RwImageAllocatePixels(RwImage* image);                                                    // 0x836ff0
RwFileFunctions* RwOsGetFileInterface(void);                                                       // 0x838980
RwImage* RwImageSetFromRaster(RwImage* image, RwRaster* raster);                                   // 0x838aa0
RwRaster* RwRasterSetFromImage(RwRaster* raster, RwImage* image);                                  // 0x838ae0
RwImage* RwImageFindRasterFormat(RwImage* ipImage, RwInt32 nRasterType, RwInt32* npWidth, RwInt32* npHeight, RwInt32* npDepth, RwInt32* npFormat); // 0x838b10

// ---- rpworld.h: atomics, clumps, geometry, materials, lights, worlds
RpAtomic* RpAtomicResyncSphere(RpAtomic* atomic);                                                  // 0x77d9e0 (name from the tree; not an SDK function)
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
RpClump* RpClumpStreamRead(RwStream* stream);                                                      // 0x77fc10
RpAtomic* RpAtomicSetFrame(RpAtomic* atomic, RwFrame* frame);                                      // 0x780710
const RpMorphTarget* RpMorphTargetCalcBoundingSphere(const RpMorphTarget* morphTarget, RwSphere* boundingSphere); // 0x7809f0 (the tree called it RpMorphTargetCalcSphere)
const RpGeometry* RpGeometryTriangleSetVertexIndices(const RpGeometry* geometry, RpTriangle* triangle, RwUInt16 vert1, RwUInt16 vert2, RwUInt16 vert3); // 0x780e80 (the tree called it RpTriangleSetIndices)
RpGeometry* RpGeometryTriangleSetMaterial(RpGeometry* geometry, RpTriangle* triangle, RpMaterial* material); // 0x780eb0 (the tree called it RpTriangleSetMaterial)
RpGeometry* RpGeometryForAllMaterials(RpGeometry* geometry, RpMaterialCallBack fpCallBack, void* data); // 0x780f80
RpGeometry* RpGeometryLock(RpGeometry* geometry, RwInt32 lockMode);                                // 0x780fc0
RpGeometry* RpGeometryUnlock(RpGeometry* geometry);                                                // 0x780ff0
RpGeometry* RpGeometryCreate(RwInt32 numVert, RwInt32 numTriangles, RwUInt32 format);              // 0x781280
RwBool RpGeometryDestroy(RpGeometry* geometry);                                                    // 0x7814b0
RpMaterial* RpMaterialCreate(void);                                                                // 0x782180
RwBool RpMaterialDestroy(RpMaterial* material);                                                    // 0x782210
RpMaterial* RpMaterialSetTexture(RpMaterial* material, RwTexture* texture);                        // 0x7823b0
RpMaterialList* _rpMaterialListDeinitialize(RpMaterialList* matList);                              // 0x782940 (the tree called it RpMaterialListDeinitialize)
RwInt32 _rpMaterialListAppendMaterial(RpMaterialList* matList, RpMaterial* material);              // 0x782b40 (the tree called it RpMaterialListAppendMaterial)
RpWorld* RpWorldAddCamera(RpWorld* world, RwCamera* camera);                                       // 0x785710
RpLight* RpLightSetColor(RpLight* light, const RwRGBAReal* color);                                 // 0x786280
RpLight* RpLightCreate(RwInt32 type);                                                              // 0x786900
RpMatFXMaterialFlags RpMatFXMaterialGetEffects(const RpMaterial* material);                        // 0x846970

// ---- rphanim.h, rpskin.h
RwMatrix* RpHAnimHierarchyGetMatrixArray(RpHAnimHierarchy* hierarchy);                             // 0x7f9920
RpHAnimHierarchy* RpHAnimFrameGetHierarchy(RwFrame* frame);                                        // 0x7f9960
RwInt32 RpHAnimIDGetIndex(RpHAnimHierarchy* hierarchy, RwInt32 ID);                                // 0x7f99a0
RwBool RpHAnimHierarchyUpdateMatrices(RpHAnimHierarchy* hierarchy);                                // 0x7f99d0
RpAtomic* RpSkinAtomicSetHAnimHierarchy(RpAtomic* atomic, RpHAnimHierarchy* hierarchy);            // 0x7fbd30
RpHAnimHierarchy* RpSkinAtomicGetHAnimHierarchy(const RpAtomic* atomic);                           // 0x7fbd50
RpSkin* RpSkinGeometryGetSkin(RpGeometry* geometry);                                               // 0x7fbd60
RwUInt32 RpSkinGetNumBones(RpSkin* skin);                                                          // 0x7fbff0
RwMatrixWeights* RpSkinGetVertexBoneWeights(RpSkin* skin);                                         // 0x7fc000
const RwMatrix* RpSkinGetSkinToBoneMatrices(RpSkin* skin);                                         // 0x7fc020

// ---- rtanim.h, rtdict.h, rtbmp.h, rtquat.h
RtAnimAnimation* RtAnimAnimationCreate(RwInt32 typeID, RwInt32 numFrames, RwInt32 flags, RwReal duration); // 0x801650
RwBool RtAnimAnimationDestroy(RtAnimAnimation* animation);                                         // 0x801720
RwBool RtAnimInterpolatorSetCurrentAnim(RtAnimInterpolator* animI, RtAnimAnimation* anim);         // 0x801db0
RwImage* RtBMPImageRead(const RwChar* imageName);                                                  // 0x802770
RtDictSchema* RtDictSchemaSetCurrentDict(RtDictSchema* schema, RtDict* dict);                      // 0x803700
RwBool RtDictDestroy(RtDict* dictionary);                                                          // 0x803940
RtDict* RtDictSchemaStreamReadDict(RtDictSchema* schema, RwStream* stream);                        // 0x803a50
RwBool RtQuatConvertFromMatrix(RtQuat* qpQuat, const RwMatrix* mpMatrix);                          // 0x81fdd0
RwV3d* RtQuatTransformVectors(RwV3d* vectorsOut, const RwV3d* vectorsIn, const RwInt32 numPoints, const RtQuat* quat); // 0x8203c0
void RtQuatSetupSlerpCache(RtQuat* qpFrom, RtQuat* qpTo, RtQuatSlerpCache* sCache);                // 0x820a30
