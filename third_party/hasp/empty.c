/* 0x4032a4 of the Aladdin HASP API: an empty callback with one stdcall argument. hasp.asm stores its address
 * in the table that the core calls through (slot 0xd2a996, between GlobalAlloc and GlobalFree). Compiler
 * output like md5.c: Visual C++ 2.0 /Od through a listing (see GTA.md). The name is ours; the argument's
 * type is not known. */

// 0x4032a4 target: _HaspEmptyStdcall1@4
void __stdcall HaspEmptyStdcall1 (int unused)
{
  return;
}
