#pragma once
// The 0x9c-byte camera settings record at 0xbfd238 (not part of gCamera). Its defaults are written by
// CCamera::SetDefaultCamSettings (0x51aaf0) and scaled by CCamera::RandomizeCamSettings (0x51a9c0), both called through a
// CCamera pointer to 0xbfd238. Field offsets and types from those two functions' stores; names from Android Core/Camera.cpp (vectors split into components).
struct CHeliCamSettings {
    CHeliCamSettings();   // 0x524420 (the static initializer's element constructor: the defaults, CCamera::SetDefaultCamSettings through a CCamera pointer)
    ~CHeliCamSettings();  // 0x51a9b0 (empty)
    float heliMoveToX;          // +0x0 float by use in 0x527df0 (draft)
    float heliMoveToY;          // +0x4 float by use in 0x527df0 (draft)
    float heliMoveToZ;          // +0x8 float by use in 0x527df0 (draft)
    float heliMoveFromX;          // +0xc float by use in 0x527df0 (draft)
    float heliMoveFromY;         // +0x10 float by use in 0x527df0 (draft)
    float heliMoveFromZ;         // +0x14 float by use in 0x527df0 (draft)
    float heliSpeed;         // +0x18
    float behindStart;         // +0x1c
    float heliHeight;         // +0x20
    float heliOutSideOfVehicle;         // +0x24
    float zoomInTime;         // +0x28
    float zoomFOVStart;         // +0x2c
    float zoomFOVEnd;         // +0x30
    float heliSpeedLookInFrontMul;         // +0x34
    float heliRollScale;         // +0x38
    float heliClip;         // +0x3c
    unsigned char gbLockDest; // +0x40
    char pad_41[3];         // +0x41
    int gLockDestTimeOut;           // +0x44
    int gLockDestHeliTimeoutDefault;           // +0x48
    float gLockedDestX;         // +0x4c float by use in 0x527df0 (draft)
    float gLockedDestY;         // +0x50 float by use in 0x527df0 (draft)
    float gLockedDestZ;         // +0x54 float by use in 0x527df0 (draft)
    int numAttemptsToFindAValidOne;           // +0x58
    unsigned char gbHeliCollided; // +0x5c
    char pad_5d[3];         // +0x5d
    int gDefaultFramesOutOfSightBeforeWeLoseTheCar;           // +0x60
    int gFramesBeenOutOfSight;           // +0x64
    float gHeliDistFOVZoomMore;         // +0x68
    float gHeliDistFOVZoomMoreMax;         // +0x6c
    float gLessFOV;         // +0x70
    float gLenToCarToPushCameraOut;         // +0x74
    float gRadiusOfSphereAroundHeli;         // +0x78
    float gZoomOutFOV;         // +0x7c
    unsigned char gbWeLostTheCar; // +0x80 (0x51aaf0 clears this byte and the next with one word store)
    unsigned char gbNoZoom; // +0x81
    char pad_82[2];         // +0x82
    float gFOVZoomBackOutFrom;         // +0x84 float by use in 0x527df0 (draft)
    unsigned char gZoomBackOut; // +0x88
    char pad_89[3];         // +0x89
    int gZoomBackOutTimeStart;           // +0x8c an int by 0x527df0's asm (the time stored when gZoomBackOut is set, read back with fild)
    int gZoomBackOutTimeEnd;           // +0x90 int by use in 0x527df0 (draft)
    float timeToZoomOut;         // +0x94
    int gZoomBackOutSpeed;           // +0x98
};
typedef char CHeliCamSettings_size_check[sizeof(CHeliCamSettings) == 0x9c || sizeof(void*) != 4 ? 1 : -1];
