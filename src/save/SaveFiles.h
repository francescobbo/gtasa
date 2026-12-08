#pragma once
// Declarations of SaveFiles.cpp functions that other units call.
struct RwCamera;

int RsCameraBeginUpdate(RwCamera* cam); // 0x6372a0 (RwBool: nonzero when the camera update began)
