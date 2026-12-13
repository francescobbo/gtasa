#pragma once
#include <stddef.h>
// A patrol route (CTaskComplexFollowPatrolRoute +0x1c; pool 0xc018cc of 0x1a4-byte records, and the
// global at 0xca6508): a count, an anim per point (two names) and the points. Names from behaviour.
#include "Vector.h"

class CPatrolRoute {
public:
    // two names (0x18 + 0x10 chars): the anim and its block (both given to CTaskSimpleRunNamedAnim).
    // gta-reversed's CPatrolRoute::PointInfo (AnimationName[24], AnimationFile[16]), same layout
    struct PointInfo {
        PointInfo() { name[0] = 0; name2[0] = 0; } // 0x470240
        PointInfo(const char* first, const char* second); // 0x46f270 both names set (strcpy)
        void CopyFrom(const PointInfo* source);           // 0x46f2d0 both names copied (strcpy)
        ~PointInfo();                    // 0x46f2b0 (empty)
        PointInfo& operator=(const PointInfo& source);       // 0x6966f0 both names copied (another out-of-line copy of CopyFrom)
        PointInfo(const PointInfo& source);        // 0x470250 both names copied, returns this (the Android source's CAnimNameDescriptor copy constructor, TaskAnims.h: From(src))
        char* GetName();                         // 0x690ae0 returns name
        char* GetName2();                        // 0x690af0 returns name2
        int Equals(const PointInfo* o); // 0x690a00 both names equal (full EAX result)
        bool IsEmpty();                      // 0x690aa0 no anim name
        bool Func_690a80(const PointInfo* o); // 0x690a80 not equal (Equals, negated)
        char name[0x18];                     // +0x0
        char name2[0x10];                    // +0x18
    };
    CPatrolRoute();                         // 0x697000
    ~CPatrolRoute() {} // inline: out-of-line copy 0x690e10, deleting dtor 0x6952f0 (pairs, then delete when flag bit 0)
    static void* operator new(size_t size); // 0x468130 the pool at 0xc018cc
    static void operator delete(void* p);   // 0x468140
    void Assign(const CPatrolRoute* o);     // 0x697070 count, then points and names up to it
    CPatrolRoute& operator=(const CPatrolRoute& o); // 0x69bc70 Assign(&o), returns this (name from behaviour: the assignment operator)
    bool Add(const CVector* pos, const PointInfo* names); // 0x470290 appends a point and its names (false when 8 are there)
    void Reverse();                         // 0x697100
    bool Equals(CPatrolRoute* o);           // 0x690e30 count, points and names up to it
    bool Func_690ee0(CPatrolRoute* o);      // 0x690ee0 not equal (Equals, negated)
    CVector* Func_690f00(int a0);                // 0x690f00 address of points[a0]
    PointInfo* Func_690f20(int a0);         // 0x690f20 address of pairs[a0]
    int Func_690f40();                      // 0x690f40 returns count
    int count;                              // +0x0
    PointInfo pairs[8];                     // +0x4
    CVector points[8];                      // +0x144
};
typedef char CPatrolRoute_size_check[sizeof(CPatrolRoute) == 0x1a4 || sizeof(void*) != 4 ? 1 : -1];

extern CPatrolRoute gScriptPatrolRoute; // 0xca6508 the route the script commands 0x754 / 0x755 build and a follow-patrol-route task reads
