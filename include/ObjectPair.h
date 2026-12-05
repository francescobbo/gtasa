#pragma once
// A pair of object handles (-1: free slot), remembered by 0x4761a0, restored as lod links by 0x476250
// (loaded by 0x5eeff0); 10 of them at 0xabc170. Name from behaviour (no RTTI).
struct CObjectPair {
    int field_0; // +0x0 handle of the object that gets the lod
    int field_4; // +0x4 handle of the lod object
};
extern CObjectPair g_abc170[10]; // 0xabc170
