#pragma once
// CUpsideDownCarCheck: shared class of the units' copies CUpsideDownCarCheck_46a, CUpsideDownCarCheck_46a7 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVehicle;
struct UpsideDownCar { // names from gta-reversed
    int m_nHandle;      // vehicle handle, -1 = free
    unsigned m_nTime;   // ms upside down
};
typedef char UpsideDownCar_size_check[sizeof(UpsideDownCar) == 8 || sizeof(void*) != 4 ? 1 : -1];
class CUpsideDownCarCheck {
public:
    bool IsCarUpsideDown(CVehicle* vehicle);               // 0x468750
    bool IsCarUpsideDownByHandle_46a650(int handle);       // 0x46a650
    void Add(int handle);                                 // 0x4687f0
    void Remove(int handle);                              // 0x468830
    char HasBeenUpsideDown(int handle);                   // 0x468860
    void UpdateTimers();                                  // 0x46a690

    UpsideDownCar m_aUpsideDownCars[6]; // +0x0 (gta-reversed m_aUpsideDownCars)
};
extern CUpsideDownCarCheck gScrB; // 0xac029c
