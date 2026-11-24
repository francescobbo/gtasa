#pragma once
// RTTI: CAEDataStream (vtable 0x8a8ce0). Only members used by matched code are declared.
// Method names describe behaviour seen at the call sites (unverified).
// Implements IStream (RTTI bases: IStream, ISequentialStream, IUnknown; 14 vtable slots).
// The destructor is NOT virtual: CAEStreamingDecoder's
// dtor deletes it with a direct ~CAEDataStream call + operator delete.
class CAEDataStream {
public:
    virtual long Slot0(); // placeholder for the 14 vtable slots
    ~CAEDataStream();                              // 0x4e6ef0
    bool     Initialise();                         // 0x4e6cc0, opens the file (CreateFileA...)
    unsigned FillBuffer(void* buf, unsigned size); // 0x4e6be0, returns bytes read
    unsigned GetCurrentPosition();                 // 0x4e6c40
    unsigned Seek(long offset, int origin);        // 0x4e6c60
    int      Close();                              // 0x4e6cb0

    char pad4[0x1c - 4];
    int field_1c; // +0x1c
    char pad20[4];
    int field_24; // +0x24
};
