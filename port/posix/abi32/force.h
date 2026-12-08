// Force-included by check.py --abi32. TaskInAirAndJump.cpp calls memcpy with no CRT include of its own; with MSVC
// 2010 a game header brings it in. Nothing else is added: intptr_t etc. only through <stddef.h> (crtdefs.h).
#pragma once
extern "C" void* memcpy(void*, const void*, __SIZE_TYPE__);
