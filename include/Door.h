#pragma once

// A door at vehicle +0x5b8. Name and member names from gta-reversed (CDoor), proved by behaviour.
struct CDoor {
    float GetAngleOpenRatio();     // 0x6f62d0 the open ratio
    bool IsFullyOpen();            // 0x6f6320
    bool IsClosed();               // 0x6f6300 fully shut
    bool Func_6f6360();            // 0x6f6360
    float Func_6f63a0();           // 0x6f63a0
    float Func_6f63d0();           // 0x6f63d0
    void Func_6f6400(float ratio); // 0x6f6400
    bool Func_6f6a90();            // 0x6f6a90
    bool Func_6f6ae0();            // 0x6f6ae0
    void Open(float ratio);        // 0x6f6270 (gta-reversed CDoor::Open)
    void Func_6f5ab0(void* veh, void* a, void* b, void* pos); // 0x6f5ab0 (the door's motion, thiscall)
    bool Process(class CAutomobile* automobile, struct CVector* previousMove, struct CVector* previousTurn, struct CVector* position); // 0x6f5ab0 swung shut (the typed form; the void* one above is Boat's call)
    bool ProcessImpact(class CAutomobile* automobile, struct CVector* previousMove, struct CVector* previousTurn, struct CVector* position); // 0x6f5ff0 knocked open
    float m_openAngle;             // +0x0 open angle
    float m_closedAngle;           // +0x4
    unsigned char m_dirn;          // +0x8 direction + extra flags (low byte of gta-reversed's uint16 m_dirn)
    char pad_9;
    unsigned char m_axis;  // +0xa the axis of m_angle
    char m_doorState;      // +0xb door motion state
    float m_angle;         // +0xc the angle
    float m_prevAngle;     // +0x10 previous angle
    float m_angVel;        // +0x14 angular speed
};
typedef char CDoor_size_check[sizeof(CDoor) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
