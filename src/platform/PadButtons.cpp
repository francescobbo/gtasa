#include "Pad.h"

// name: Android CPad::LeftShoulder1JustDown (same body)
// 0x54f930
bool CPad::LeftShoulder1JustDown() {
    return this->NewState.LeftShoulder1 && !this->OldState.LeftShoulder1;
}

// name: Android CPad::RightShoulder1JustDown (same body)
// 0x54f990
bool CPad::RightShoulder1JustDown() {
    return this->NewState.RightShoulder1 && !this->OldState.RightShoulder1;
}

// name: Android CPad::DPadUpJustDown (same body)
// 0x54f9d0
bool CPad::DPadUpJustDown() {
    return this->NewState.DPadUp && !this->OldState.DPadUp;
}

// name: Android CPad::ButtonTriangleJustDown (ButtonTriangle new && !old; same body)
// 0x54fad0
bool CPad::ButtonTriangleJustDown() {
    return this->NewState.ButtonTriangle && !this->OldState.ButtonTriangle;
}

// name: Android CPad::ButtonCircleJustDown (ButtonCircle new && !old)
// 0x54faf0
bool CPad::ButtonCircleJustDown() {
    return this->NewState.ButtonCircle && !this->OldState.ButtonCircle;
}
