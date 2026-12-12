// CTrainNode accessors (all functions are CTrainNode:: by mangled name; class from include/TrainNode.h).
// Func_705640 is the only function here that does not match yet (0x705640 writes a float triple).
#include "TrainNode.h"

// 0x705580
void CTrainNode::SetX(float a0) { x = (int)(a0 * 8.0); }

// 0x7055a0
void CTrainNode::SetY(float a0) { y = (int)(a0 * 8.0); }

// 0x7055c0
void CTrainNode::SetZ(float a0) { z = (int)(a0 * 8.0); }

// 0x7055e0
float CTrainNode::GetX() { return x * 0.125; }

// 0x705600
float CTrainNode::GetY() { return y * 0.125; }

// 0x705620
float CTrainNode::GetZ() { return z * 0.125; }

// 0x705680
void CTrainNode::SetDistanceFromStart(float a0) { dist = (int)(a0 * 3.0); }

// 0x7056c0
float CTrainNode::GetDistanceFromStart() { return dist / 3.0; }


// 0x705640
float* CTrainNode::Func_705640(float* param_2) {
    short sVar1 = y;
    short sVar2 = z;
    float fVar3 = (float)0.125;
    *param_2 = (float)(int)x * fVar3;
    param_2[1] = (float)(int)sVar1 * fVar3;
    param_2[2] = (float)(int)sVar2 * fVar3;
    return param_2;
}
