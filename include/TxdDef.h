#pragma once
// A texture dictionary slot of the "TexDictionary" pool (12 bytes; created in 0x766560).
struct CTxdDef {
    unsigned GetHash(); // 0x765da0
    void* txd;     // +0x0 the RwTexDictionary
    short refCount; // +0x4 reference count; name: Android TxdDef::refCount
    short parent;  // +0x6, -1 = none
    unsigned hash; // +0x8, HashKeyUpper of the name
};
