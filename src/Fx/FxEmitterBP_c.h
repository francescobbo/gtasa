#pragma once

// declared for the units that call them (tools/declhome.py --move)
void RotateAboutAxis(CVector* out, CVector* in, CVector* axis, float angle);                                             // 0x4a8030 in rotated about the unit axis (radians)
