// Boundary: unproven: one method of CTaskGangHassleVehicle (0x688620), a fragment next to TaskGangHassleVehicle.cpp; named by content.
// units.txt row 0x68861a-0x688710: CTaskGangHassleVehicle::GetTargetHeading (name from gta-reversed; the same
// behaviour: field_14 selects +-right / +-forward of the vehicle's matrix, and the result is its heading).
#include "Task.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Matrix.h"
#include "Vector.h"
#include "tasks/TaskComplexClasses.h"

float LimitAngle(float a);                                                        // 0x54ca40
float GetRadianAngleBetweenPoints_54cae0(float x1, float y1, float x2, float y2); // 0x54cae0

// 0x688620
float CTaskGangHassleVehicle::GetTargetHeading(CPed*) {
    CMatrix* q = m_Vehicle->m_matrix;
    CVector l = q->up;
    CVector a = q->right;
    if (m_nHasslePosId == 0 || m_nHasslePosId == 2) {
        l = a;
    } else if (m_nHasslePosId == 1 || m_nHasslePosId == 3) {
        l.x = -a.x;
        l.y = -a.y;
        l.z = -a.z;
    } else if (m_nHasslePosId == 4) {
        l = q->up;
    } else if (m_nHasslePosId == 5) {
        l.x = -l.x;
        l.y = -l.y;
        l.z = -l.z;
    }
    float angle = GetRadianAngleBetweenPoints_54cae0(l.x, l.y, 0.0f, 0.0f);
    return LimitAngle(angle);
}
