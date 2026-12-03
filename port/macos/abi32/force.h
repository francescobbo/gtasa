// Force-included by check.py --abi32: what the real MSVC 2010 / SDK 7.1 headers make visible transitively
// (crtdefs.h: intptr_t / uintptr_t; windows.h -> string.h).
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
