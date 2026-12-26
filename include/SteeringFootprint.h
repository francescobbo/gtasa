#pragma once
#include "Vector.h"
// The two crossing rectangles (a horizontal and a vertical one: origin and axis each) that the car steering
// (0x428310 and its callers in Entity/Vehicle/CarRoadLinks.cpp) builds for a vehicle or an obstacle. Name ours, from behaviour.
struct SteeringFootprint {
    CVector horizontalOrigin;
    CVector horizontalAxis;
    CVector verticalOrigin;
    CVector verticalAxis;
};
