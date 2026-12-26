#pragma once
// Moved from PlacedSlotParams.cpp (class-in-header lint).
// placeholder kept for Func_46f320 only: it writes the byte at +0xe of an object whose class is not
// proved (CEntity has no field there). GetModellingMatrix is CEntity::GetModellingMatrix (its view was CEntity's +0x18).
// name inferred: only a byte at +0xe is written (0x46f320); owner not proved
class CByteField_e {
public:
    void Func_46f320(char a0);
    char pad_0[0xe];
    char field_e; // +0xe
};
