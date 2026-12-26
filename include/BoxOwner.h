#pragma once
// Moved from Collision/BoxOwner.cpp under its current name (no address in it). "name inferred": a wrapper whose only
// method calls the CBox constructor 0x41a870 on this (a class that starts with a CBox) and returns this; the fields are not proved.
#include "Box.h"
class CBoxOwner : public CBoundingBox {
public:
    CBoxOwner();
};
