#pragma once
// Class family CBaseModelInfo (RTTI; build/classes.tsv)..
// Argument counts from `ret imm`, return types from trivial overrides
// (void where no trivial override shows one). Args are `int` placeholders.
// Fields: CBaseModelInfo ctor 0x4cea20 / Init 0x4ceaf0 / AddRef 0x4ceb90 / SetColModel 0x4cebb0
// Sizes: the model stores' element sizes (Models/ModelInfoClasses.cpp).
class CColModel;
struct RwObject;
struct RwMatrix;

class C2dEffect;
class CAtomicModelInfo;
class CDamageAtomicModelInfo;
class CLodAtomicModelInfo;
class CTimeInfo;
struct RpClump;
struct RwObject;
class CBaseModelInfo { // vtable 0x8a5714
public:
    unsigned GetNameKey_406f60(); // 0x406f60
    CColModel* GetColModel_406fa0(); // 0x406fa0
    RwObject* GetRwObject_406fc0(); // 0x406fc0
    CBaseModelInfo();      // 0x4cea20 (the derived constructors call it, never inline it)
    virtual ~CBaseModelInfo() {}                // slot 0: scalar deleting dtor 0x4ceac0 (the dtor itself is inline in every derived one)
    virtual CAtomicModelInfo* AsAtomicModelInfoPtr();       // 0x4cea50
    virtual CDamageAtomicModelInfo* AsDamageAtomicModelInfoPtr(); // 0x4cea60
    virtual CLodAtomicModelInfo* AsLodAtomicModelInfoPtr();    // 0x4cea70
    virtual char GetModelType() = 0;
    virtual CTimeInfo* GetTimeInfo(); // 0x4cea80
    virtual void Init();         // 0x4ceaf0
    virtual void Shutdown(); // 0x4ced70 (0x4cee90 calls it)
    virtual void DeleteRwObject() = 0;
    virtual int GetRwModelType() = 0;
    virtual RpClump* CreateInstanceMat(RwMatrix* a0) = 0; // the CreateInstance(RwMatrix*) overload (distinct name: MSVC groups overloaded virtuals in the vtable)
    virtual RwObject* CreateInstance() = 0;          // CreateInstance
    virtual void SetAnimFile(const char* a0);            // 0x4cea90
    virtual void ConvertAnimFileIndex();         // 0x4ceaa0
    virtual int GetAnimFileIndex();              // 0x4ceab0
    unsigned m_nKey;                             // +0x4 name hash (HashKeyUpper; FindOtherTimeModel compares it)
    short m_nRefCount;                           // +0x8 (AddRef/RemoveRef; ctor 0; signed: Streaming tests > 0 / < 1)
    short m_nTxdIndex;                           // +0xa (ctor/Init -1)
    unsigned char m_nAlpha;                      // +0xc (Streaming: a[0xc] on an atomic model)
    unsigned char m_n2dfxCount;                  // +0xd (SetAtomic adds the geometry's 2d effect count)
    short m_n2dEffectIndex;                      // +0xe (Init -1)
    short m_nObjectInfoIndex;                    // +0x10 (Init -1)
    unsigned short m_nFlags;                     // +0x12 (Init 0xc0; see Flags12)
    CColModel* m_pColModel;                      // +0x14
    float m_fDrawDistance;                       // +0x18 (Init 2000.0)
    RwObject* m_pRwObject;  // +0x1c the atomic or clump
    void ClearTexDictionary();  // 0x4ceb60
    void SetTexDictionary(const char* name); // 0x4ceb30
    void SetColModel(CColModel* col, bool owns); // 0x4cebb0 (a CColModel*; owns = flag 0x80, passed on to the day/night twin)
    void Add2dEffect(C2dEffect* fx);  // 0x4ced30
    void SetupVehicleUpgradeFlags(const char* name); // 0x4ce530 flags +0x12 from the name prefix (bumpers, wheels, ...)
    void DeleteCollision();                      // 0x4cec50 (inlined into Shutdown 0x4ced70) frees the col model when flag 0x80 says it is owned
    void AddTexDictionaryRef();  // 0x4ceb70
    void RemoveTexDictionaryRef(); // 0x4ceb80
    void AddRef();          // 0x4ceb90 (Entity.cpp: CreateRwObject)
    float Func_406f70();                         // 0x406f70 m_fDrawDistance times the draw distance factor (0xbfc538)
    void Func_406f90(char alpha);                // 0x406f90 sets m_nAlpha
    void SetModelName(const char* name);  // 0x406fd0 m_nKey = HashKeyUpper(name)
    C2dEffect* Get2dEffect(int i);                   // 0x4cec80 effect i: the geometry's own, then the store's (was declared on per-unit copies)
    RwObject* Func_4ce460(float dist);               // 0x4ce460 m_pRwObject when dist is below m_fDrawDistance times the factor (0xbfc538), else 0
    void Func_4ce9c0(int on);                    // 0x4ce9c0 sets or clears bit 7 (0x80) of m_nFlags
    void SetBit5(int on);                    // 0x542200 sets or clears bit 5 (0x20) of m_nFlags
    void SetHasBeenPreRendered(int on);                    // 0x4ce290 sets or clears bit 0 (0x1) of m_nFlags (defined in src/Events/EventHandler.cpp)
    int IsWithinDrawDistance(float dist);                 // 0x4ce2b0 1 when dist is below m_fDrawDistance times the factor (0xbfc538), else 0
    void SetDrawDistance(float d);                   // 0x4cf540 sets m_fDrawDistance
    void SetBit9(int on);                    // 0x407360 sets or clears bit 9 (0x200) of m_nFlags
    void Func_5cd8a0(int on);                    // 0x5cd8a0 sets or clears bit 1 (0x2) of m_nFlags (src/Collision/ColAccel.cpp)
    void Func_5cd8c0(int on);                    // 0x5cd8c0 bit 2 (0x4)
    void Func_5cd8e0(int on);                    // 0x5cd8e0 bit 3 (0x8)
    void Func_5cd900(int on);                    // 0x5cd900 bit 4 (0x10)
    void Func_5cd920(int on);                    // 0x5cd920 bit 6 (0x40)
    void Func_5cd940(short v);                   // 0x5cd940 sets m_nObjectInfoIndex
    void Func_5cd950(int on);                    // 0x5cd950 bit 8 (0x100)
    void Func_5cdaa0(int on);                    // 0x5cdaa0 bit 10 (0x400)
    void Func_5cdb60(int on);                    // 0x5cdb60 bit 8 (0x100), a second copy of 0x5cd950
    void Func_5cdb90(int on);                    // 0x5cdb90 bit 10 (0x400), a second copy of 0x5cdaa0
    // kind setters (flags bits 11-14, see Flags12): when on, kind := the number in the comment; off: no change
    void Func_5cd980(int on);                    // 0x5cd980 kind 4
    void Func_5cd9b0(int on);                    // 0x5cd9b0 kind 5
    void Func_5cd9e0(int on);                    // 0x5cd9e0 kind 6
    void Func_5cda10(int on);                    // 0x5cda10 kind 7
    void Func_5cda40(int on);                    // 0x5cda40 kind 1
    void Func_5cda70(int on);                    // 0x5cda70 kind 2
    void Func_5cdad0(int on);                    // 0x5cdad0 kind 10
    void Func_5cdb00(int on);                    // 0x5cdb00 kind 11
    void Func_5f6f20(int on);                    // 0x5f6f20 bit 9 (0x200), a second copy of 0x407360 (src/render/CustomPipelines.cpp)
    // the flag word at +0x12 as bits (a type only; the class declares no fields yet): kind = bits 11-14
    struct Flags12 {
        unsigned short low : 10;
        unsigned short bit10 : 1;
        unsigned short kind : 4;
        unsigned short bit15 : 1;
    };
    void RemoveRef(); // 0x4ceba0 (Entity.cpp: DeleteRwObject)
};

struct RpAtomic;
class CAtomicModelInfo : public CBaseModelInfo { // vtable 0x8a576c
public:
    CAtomicModelInfo();                      // 0x4cf570
    virtual ~CAtomicModelInfo();             // 0x4cf600 (scalar deleting dtor 0x4d0340)
    virtual CAtomicModelInfo* AsAtomicModelInfoPtr();    // 0x4cf590
    virtual char GetModelType();             // 0x4cf5a0
    virtual void Init();                     // 0x4ce3d0
    virtual void DeleteRwObject();           // 0x4ce3e0
    virtual int GetRwModelType();            // 0x4cf5b0
    virtual RpClump* CreateInstanceMat(RwMatrix* a0); // 0x4ce490
    virtual RwObject* CreateInstance();          // 0x4ce4f0
    virtual void SetAtomic(RpAtomic* a0);    // 0x4ce300
    int Func_4224b0();                       // 0x4224b0 flags +0x12 & 0x7800 is 0x800 or 0x1000 (from Object.cpp)
};
typedef char CAtomicModelInfo_size_check[sizeof(CAtomicModelInfo) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

struct RwObject;
class CClumpModelInfo : public CBaseModelInfo { // vtable 0x8a58d4
public:
    CClumpModelInfo() {}                     // 0x4cf750 out-of-line copy (Models/ModelInfoClasses.cpp, for the store's initializer); the vehicle ctor 0x4d1810 inlines it
    virtual ~CClumpModelInfo() {}            // 0x4cf7b0 out-of-line copy (Models/ModelInfoClasses.cpp); the vehicle / weapon / ped dtors inline it (scalar deleting dtor 0x4d0430)
    virtual char GetModelType();             // 0x4cf780
    virtual void Init();                     // 0x4cee70
    virtual void Shutdown();                 // 0x4cee90
    virtual void DeleteRwObject();           // 0x4ceea0
    virtual int GetRwModelType();            // 0x4cf790
    virtual RpClump* CreateInstanceMat(RwMatrix* a0); // 0x4cf160
    virtual RwObject* CreateInstance();          // 0x4cf190: CreateInstance
    virtual void SetAnimFile(const char* a0);        // 0x4cf260
    virtual void ConvertAnimFileIndex();     // 0x4cf2b0
    virtual int GetAnimFileIndex();          // 0x4cf7a0
    virtual CColModel* GetBoundingBox();            // 0x4cf770
    virtual void SetClump(RpClump* a0);           // 0x4cefb0
    void SetFrameIds(void* table);           // 0x4cf4c0 gives the named frames of the clump their ids (table: name, id, flags entries; flag 1 skipped); the vehicle SetClump passes gVehicleFrameIds_917730[type], the ped one 0x916250
    union {
        int m_nAnimFileIndex; // +0x20 (Init -1)
        char* m_animFileName; // SetAnimFile keeps a copy of the name here
    };
};
typedef char CClumpModelInfo_size_check[sizeof(CClumpModelInfo) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

class CLodAtomicModelInfo : public CAtomicModelInfo { // vtable 0x8a57fc
public:
    CLodAtomicModelInfo();                   // 0x4cf650
    virtual ~CLodAtomicModelInfo();          // 0x4cf690 (scalar deleting dtor 0x4d03a0)
    virtual CLodAtomicModelInfo* AsLodAtomicModelInfoPtr(); // 0x4cf680
    virtual char GetModelType();             // 0x4cf670
    virtual void Init();                     // 0x4cf530
    short m_numChildren;  // +0x20 (ctor 0xcf650 zeroes the dword)
    short m_numChildrenRendered;             // +0x22
};
typedef char CLodAtomicModelInfo_size_check[sizeof(CLodAtomicModelInfo) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
typedef char CBaseModelInfo_size_check[sizeof(CBaseModelInfo) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
extern CBaseModelInfo* gModelInfos[20000]; // 0xb12818
