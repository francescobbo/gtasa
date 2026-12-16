#pragma once

#include "MouseState.h"
#include "Maths.h"

class CPad;
extern float gTimeStep; // 0xc0fd50

// The mouse state is shared, but each read still evaluates the pad lookup.
static inline const CMouseControllerState& MouseMovement(CPad*) { return gMouseCur; }
static inline float InputMin(float a, float b) { return a < b ? a : b; }
static inline float InputMax(float a, float b) { return a > b ? a : b; }
static inline float InputStep() { return gTimeStep; }

// Unlike the float helpers above, these preserve intermediate x87 precision.
// Arguments can be evaluated twice, as in the Hydra nozzle input.
#define INPUT_MIN(a, b) ((a) < (b) ? (a) : (b))
#define INPUT_MAX(a, b) ((a) > (b) ? (a) : (b))
