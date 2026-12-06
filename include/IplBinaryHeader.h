#pragma once
#include "FileObjectInstance.h"
#include "FileCarGenerator.h"
// The header of a binary IPL stream ("bnry"; src/IplStore.cpp 0x405cc0 / 0x406140 read it). The layout is the file's:
// only what those loaders read is declared, the rest is padding; the size is open (no size check).
// +0x1c and +0x3c hold a file offset when the stream is read and the address of the records once the loader has
// relocated them (the loaders add the stream's own address).
struct CIplBinaryHeader {
    char magic[4];       // +0x0 "bnry"
    short numInstances;  // +0x4 object instance records (0x28 bytes each)
    char pad_6[0xe];     // +0x6
    short numCarGens;    // +0x14 parked car generator records (0x30 bytes each)
    char pad_16[6];      // +0x16
    CFileObjectInstance* instances; // +0x1c offset of the instance records, relocated in place
    char pad_20[0x1c];   // +0x20
    CFileCarGenerator* carGens; // +0x3c offset of the car generator records, relocated in place
};
