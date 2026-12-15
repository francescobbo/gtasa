#pragma once
// CInterestingEvents: the object at 0xc97e88 (0x158 bytes). Name and members are gta-reversed's
// (InterestingEvents.h); the layout below matches gta-reversed field by field and the code of 0x61e7b0 and
// 0x61e970 (the placeholder names of the members are kept until their roles are proven).
#include "Entity.h"
#include "Vector.h"

class CPed;

// one interesting event: its type, its time (ms) and the entity it is about (gta-reversed TInterestingEvent)
struct TInterestingEvent {
    int field_0;     // +0x0 type
    int field_4;     // +0x4 time
    CEntity* entity; // +0x8
}; // 0xc

class CInterestingEvents {
public:
    CInterestingEvents();          // 0x61e7b0
    void Add(int what, CPed* ped); // 0x61e970 (gta-reversed Add(EType, CEntity*))
    // the next three names are gta-reversed's (GetInterestingEvent, InvalidateEvent, InvalidateNonVisibleEvents, ScanForNearbyEntities), matched by behaviour
    TInterestingEvent* GetInterestingEvent();                   // 0x61eca0 the slot to look at (the kept one while its time lasts, else the most important)
    void InvalidateEvent(TInterestingEvent* e);                 // 0x61ed60 frees the slot e
    void InvalidateNonVisibleEvents();                          // 0x61edc0 frees the slots whose entity the camera cannot see
    void ScanForNearbyEntities();                               // 0x621ff0 peds and drivers around the area's centre become events
    ~CInterestingEvents() {
        for (int i = 0; i < 8; i++) {
            if (refs[i].entity) {
                refs[i].entity->CleanUpOldReference(&refs[i].entity);
                refs[i].entity = 0;
            }
        }
    }
    TInterestingEvent refs[8]; // +0x0 (gta-reversed m_Events)
    unsigned char bytes[29];   // +0x60 (gta-reversed m_nPriorities)
    char pad_7d;
    unsigned short times[29]; // +0x7e (gta-reversed m_nDelays)
    int counts[29];           // +0xb8 (gta-reversed m_nEndsOfTime)
    unsigned char m_scanFlags;  // +0x12c flags (bit 0: the scan is on)
    char pad_12d[3];
    int m_CurrentFrameCounter;     // +0x130 frame counter of the last scan (gta-reversed, by use)
    int m_nLastScanTimeUpdate;     // +0x134 time of the last scan (gta-reversed, by use)
    float m_fRadius;   // +0x138 how far ahead of the player the area's centre lies (gta-reversed m_fRadius, 30.0)
    CVector m_vecCenter; // +0x13c the area's centre (updated once a frame) (gta-reversed, by use)
    CVector field_148; // +0x148 the camera-to-player direction in 2d (or the player's forward)
    char m_nInterestingEvent;    // +0x154 (gta-reversed m_nInterestingEvent, -1)
    char pad_155[3];
};
typedef char CInterestingEvents_size_check[sizeof(CInterestingEvents) == 0x158 || sizeof(void*) != 4 ? 1 : -1];
// 0xc97e88 (the global object; its constructor and destructor run from 0x89bc20 / 0x89dc20)
extern CInterestingEvents gInterestingEvents; // 0xc97e88
