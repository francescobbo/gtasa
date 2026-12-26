// Boundary: unproven: kept whole; animation tasks (CTaskSimpleAnim, CTaskSimpleRun*Anim, CTaskSimplePlayHandSignalAnim, CTaskComplexPlayHandSignalAnim)
// 0x639d60-0x63b931: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "AnimCloneFlags.h"
#include "AnimBlendAggregate.h"
#include "events/EventClasses.h"
#include "HandObject.h"
#include "IkMgr.h"
#include "PedIntelligence.h"
#include "Streaming.h"
#include "StreamingInfo_407.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "World.h"
#include "TaskAnimations.h"


struct AnimFlagsBits {
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char b3 : 1;
    unsigned char b4 : 1;
    unsigned char b5 : 1;
    unsigned char b6 : 1;
    unsigned char b7 : 1;
};
#define ANIM_FLAGS(t) (*(AnimFlagsBits*)&(t)->field_c)

// field_c, as bitfields (m_bIsFinished, m_bDontInterrupt, m_bHoldLastFrame): three bitfield
// stores give the original's load order (old byte first) in the ctors that inline this one
struct AnimTaskBits_ { unsigned char finished : 1, dontInterrupt : 1, holdLastFrame : 1; };
struct NamedAnimBits_ {
    unsigned char finished : 1, dontInterrupt : 1, holdLastFrame : 1, pad3 : 1,
                  runInSequence : 1, offsetAtEnd : 1, offsetAvailable : 1, pad7 : 1;
};
int CTaskComplexPlayHandSignalAnim::ms_animBlock = -1; // 0x946644

// 0x639d60
CTaskSimpleAnim::CTaskSimpleAnim(char a0) {
    m_pAnim = 0;
    ((AnimTaskBits_*)&field_c)->finished = false;
    ((AnimTaskBits_*)&field_c)->dontInterrupt = false;
    ((AnimTaskBits_*)&field_c)->holdLastFrame = a0;
}


static inline bool IsAnimFlagSet(CAnimBlendAssociation* anim, int flag) { return (anim->flags & flag) != 0; }

// b: 2 (urgent) or 1 drop the anim at once; else it is blended out (unless +0xc bit 2) and the
// task only ends when +0xc bit 2 is set. Kept (bit 1 set) for everything but an event 0x20 (whose
// task, +0x10, of type 0x191 lets the anim run on)
// 0x639e50
bool CTaskSimpleAnim::MakeAbortable(CPed* p, int b, CEvent* e) {
    CPed* ped = p;
    CEvent* ev = e;
    float blend = -4.0f;
    if (b == 2) {
        field_c &= ~4;
        blend = -1000.0f;
    } else if (field_c & 2) {
        if (ev && ev->GetEventType() != 0x20)
            return false;
    }
    CTask* t;
    if (ev && ev->GetEventType() == 0x20 && (t = ((CEventScriptCommand*)ev)->m_task) != 0 && t->GetTaskType() == 0x191) {
        if (m_pAnim)
            m_pAnim->flags |= 4;
    } else if (m_pAnim) {
        m_pAnim->flags |= 4;
        if (!(field_c & 4)) {
            CAnimBlendAssociation* a = m_pAnim;
            if (IsAnimFlagSet(a, 16))
                a->blendDelta = blend;
            else
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, -blend);
        }
    }
    if (b == 1 || b == 2 || (field_c & 4)) {
        if (m_pAnim) {
            m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            field_c |= 1;
            m_pAnim = 0;
        }
        return true;
    }
    return false;
}

// 0x639f60
void FinishRunAnimCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleAnim* task = (CTaskSimpleAnim*)p1;
    task->field_c |= 1;
    task->m_pAnim = 0;
}

// CTaskSimpleRunAnim's ctors (a CTaskSimpleAnim: +0x8 the anim, +0xc bit 2 the flag, +0x10 group,
// +0x14 id, +0x18 blend delta, +0x1c the task type). The CTaskSimpleAnim base ctor (0x639d60) is inlined.
// 0x639f80 target: ??0CTaskSimpleRunAnim@@QAE@HHMD@Z
CTaskSimpleRunAnim::CTaskSimpleRunAnim(int group, int id, float blend, char flag) : CTaskSimpleAnim(flag) {
    m_nAnimGroup = group;
    m_nAnimId = id;
    m_fBlendDelta = blend;
    m_nTaskType = 0x190;
}

// the name is not kept
// 0x639fd0 target: ??0CTaskSimpleRunAnim@@QAE@HHMFPBDD@Z
CTaskSimpleRunAnim::CTaskSimpleRunAnim(int group, int id, float blend, short type, const char* name, char flag) : CTaskSimpleAnim(flag) {
    m_fBlendDelta = blend;
    m_nAnimGroup = group;
    m_nAnimId = id;
    m_nTaskType = type;
}

// Zeroes the timer fields in the member-initialisation phase (the shared header's CTaskTimerData
// has no constructor). Its result gives the Vec offset's first zero, evaluated before the vector.
static inline float InitNamedTimer_63a060(CTaskTimerData& t, float v) {
    t.start = 0;
    t.length = 0;
    t.set = false;
    t.reset = false;
    return v;
}

// 0x63a060
CTaskSimpleRunNamedAnim::CTaskSimpleRunNamedAnim(const char* anim, const char* block, int flags, float blend, int time,
                                                 bool b1, bool b4, bool b5, bool b2)
    : CTaskSimpleAnim(b2), m_fBlendDelta(blend), m_Time(time),
      m_vecOffsetAtEnd(InitNamedTimer_63a060(m_Timer, 0.0f), 0.0f, 0.0f), m_animFlags(flags) {
    ((NamedAnimBits_*)&field_c)->dontInterrupt = b1;
    ((NamedAnimBits_*)&field_c)->runInSequence = b4;
    ((NamedAnimBits_*)&field_c)->offsetAtEnd = b5;
    ((NamedAnimBits_*)&field_c)->offsetAvailable = false;
    strcpy(m_animName, anim);
    strcpy(m_animGroupName, block);
    CAnimBlock* b = CAnimManager::GetAnimationBlock(m_animGroupName);
    this->m_pAnimHierarchy = b ? CAnimManager::GetAnimation(m_animName, b) : 0;
}

// 0x63a170
int CTaskSimpleRunNamedAnim::GetTaskType() { return 401; }

// 0x63a1f0
void CTaskSimpleRunNamedAnim::OffsetPedPosition(CPed* p) {
    CPed* ped = p;
    ((CEntity*)ped)->UpdateRpHAnim();
    ped->m_flags |= 0x800000;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector v;
    CVector* d = Multiply3x3_MV(&v, ped->m_matrix, &m_vecOffsetAtEnd);
    pos->x = d->x + pos->x;
    pos->y = d->y + pos->y;
    pos->z = d->z + pos->z;
    field_c &= ~0x40;
}

// 0x63a2c0 target: ??0CTaskSimpleRunTimedAnim@@QAE@HHMMHFPBDD@Z
CTaskSimpleRunTimedAnim::CTaskSimpleRunTimedAnim(int group, int id, float blend, float delta, int time, short type,
                                                 const char* name, char flag)
    : CTaskSimpleAnim(flag), m_animGrpId(group), m_animId(id), m_blendDelta(blend), m_unused1(delta), m_durationMs(time), task_type(type) {}

// 0x63a540
CTaskSimplePlayHandSignalAnim::CTaskSimplePlayHandSignalAnim(int animGroup, float blendDelta, char alternateModel, char keepAnim)
    : CTaskSimpleAnim(keepAnim) {
    m_PlayerIdlesAnimBlockId = animGroup;
    m_AnimBlenDelta = blendDelta;
    m_DoUseFatHands = alternateModel != 0;
    m_LeftHand[0] = 0;
    m_LeftHand[1] = 0;
}

// 0x63a590
int CTaskSimplePlayHandSignalAnim::GetTaskType() { return 425; }

// 0x63a5a0
CTaskSimplePlayHandSignalAnim::~CTaskSimplePlayHandSignalAnim() {
    if (m_LeftHand[0]) {
        WorldRemove(m_LeftHand[0]);
        delete m_LeftHand[0];
        --gNumTempObjects;
    }
    if (m_LeftHand[1]) {
        WorldRemove(m_LeftHand[1]);
        delete m_LeftHand[1];
        --gNumTempObjects;
    }
}

// 0x63a640
bool CTaskSimplePlayHandSignalAnim::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    return CTaskSimpleAnim::MakeAbortable(ped, priority, event);
}

// 0x63a650
void CTaskSimplePlayHandSignalAnim::StartAnim(CPed* ped) {
    float random = (float)((rand() & 0xffff) * 0.000030517578125);
    int animation = 0x140 - (int)(random * -5.0);
    if (ped->GetHeldEntity() || gIkMgr.HasChain(0, ped) || ped->m_weapons[ped->m_currentWeaponSlot].type != 0) {
        CAnimBlendAssociation* anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x4e, animation, m_AnimBlenDelta);
        m_pAnim = anim;
        anim->SetFinishCallback(FinishRunAnimCB, this);
        if (m_PlayerIdlesAnimBlockId != -1) {
            if (m_DoUseFatHands) {
                m_LeftHand[0] = new CHandObject(0x18c, ped, true);
                if (m_LeftHand[0]) {
                    WorldAdd(m_LeftHand[0]);
                    CAnimBlendStaticAssociation* association = CAnimManager::GetAnimAssociation(0x4f, m_PlayerIdlesAnimBlockId);
                    CAnimManager::AddAnimation(m_LeftHand[0]->m_rwObject, association->hier, 0);
                    ++gNumTempObjects;
                }
            } else {
                m_LeftHand[0] = new CHandObject(0x18a, ped, true);
                if (m_LeftHand[0]) {
                    WorldAdd(m_LeftHand[0]);
                    CAnimBlendStaticAssociation* association = CAnimManager::GetAnimAssociation(0x4f, m_PlayerIdlesAnimBlockId);
                    CAnimManager::AddAnimation(m_LeftHand[0]->m_rwObject, association->hier, 0);
                    ++gNumTempObjects;
                }
            }
        }
    } else {
        CAnimBlendAssociation* anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x4d, animation, m_AnimBlenDelta);
        m_pAnim = anim;
        anim->SetFinishCallback(FinishRunAnimCB, this);
        if (m_PlayerIdlesAnimBlockId != -1) {
            if (m_DoUseFatHands) {
                m_LeftHand[0] = new CHandObject(0x18c, ped, true);
                if (m_LeftHand[0]) {
                    WorldAdd(m_LeftHand[0]);
                    CAnimBlendStaticAssociation* association = CAnimManager::GetAnimAssociation(0x4f, m_PlayerIdlesAnimBlockId);
                    CAnimManager::AddAnimation(m_LeftHand[0]->m_rwObject, association->hier, 0);
                    ++gNumTempObjects;
                }
            } else {
                m_LeftHand[0] = new CHandObject(0x18a, ped, true);
                if (m_LeftHand[0]) {
                    WorldAdd(m_LeftHand[0]);
                    CAnimBlendStaticAssociation* association = CAnimManager::GetAnimAssociation(0x4f, m_PlayerIdlesAnimBlockId);
                    CAnimManager::AddAnimation(m_LeftHand[0]->m_rwObject, association->hier, 0);
                    ++gNumTempObjects;
                }
            }
            if (m_PlayerIdlesAnimBlockId != -1) {
                if (m_DoUseFatHands) {
                    m_LeftHand[1] = new CHandObject(0x18d, ped, false);
                    if (m_LeftHand[1]) {
                        WorldAdd(m_LeftHand[1]);
                        CAnimBlendStaticAssociation* association = CAnimManager::GetAnimAssociation(0x50, m_PlayerIdlesAnimBlockId);
                        CAnimManager::AddAnimation(m_LeftHand[1]->m_rwObject, association->hier, 0);
                        ++gNumTempObjects;
                    }
                } else {
                    m_LeftHand[1] = new CHandObject(0x18b, ped, false);
                    if (m_LeftHand[1]) {
                        WorldAdd(m_LeftHand[1]);
                        CAnimBlendStaticAssociation* association = CAnimManager::GetAnimAssociation(0x50, m_PlayerIdlesAnimBlockId);
                        CAnimManager::AddAnimation(m_LeftHand[1]->m_rwObject, association->hier, 0);
                        ++gNumTempObjects;
                    }
                }
            }
        }
    }
}

// 0x63a990
CTaskComplexPlayHandSignalAnim::CTaskComplexPlayHandSignalAnim(int a0, float a1) {
    m_AnimBlenDelta = a1;
    field_14 &= 248;
    m_AnimationId = a0;
}

// 0x63a9c0
int CTaskComplexPlayHandSignalAnim::GetTaskType() { return 426; }

// 0x63ab70
int CTaskComplexPlayHandSignalAnim::Group(CPed* ped) {
    int type = ped->m_pedType;
    if (type == 7)
        return 0x140;
    if (type == 8)
        return 0x141;
    if (type == 9)
        return 0x142;
    if (type == 11)
        return 0x144;
    return type == 14 ? 0x143 : -1;
}

// 0x63abd0
bool CTaskComplexPlayHandSignalAnim::AlternateModels(CPed* ped) {
    switch (ped->m_modelIndex) {
        case 0x67:
        case 0x69:
        case 0x6b:
            return true;
        default:
            return false;
    }
}


// Stand still while the animation and hand models stream in.
// 0x63ac00
CTask* CTaskComplexPlayHandSignalAnim::CreateFirstSubTask(CPed* actor) {
    CPed* ped = actor;
    if (gIkMgr.HasChain(1, ped))
        return 0;
    if (m_AnimationId == -1)
        m_AnimationId = Group(ped);
    if (m_AnimationId == -1)
        return 0;
    if (AlternateModels(ped))
        field_14 |= 8;
    else
        field_14 &= ~8;
    return new CTaskSimpleStandStill(0, true, false, 8.0f);
}

// 0x63acc0
CTask* CTaskComplexPlayHandSignalAnim::CreateNextSubTask(CPed* p) { return 0; }

static inline int Random1500_63a() {
    float fraction = (float)((rand() & 0xffff) * 0.000030517578125);
    return (int)(fraction * 1500.0);
}
// 0x63a9d0
CTask* CTaskComplexPlayHandSignalAnim::CreateSubTask(int type) {
    switch (type) {
        case 203:
            return new CTaskSimpleStandStill(0, true, false, 8.0f);
        case 425: {
            CTaskComplexPlayHandSignalAnim* signal = this;
            CTaskComplexSequence* sequence = new CTaskComplexSequence;
            CTask* pause = new CTaskSimpleStandStill(Random1500_63a(), false, false, 8.0f);
            sequence->AddTask(pause);
            sequence->AddTask(new CTaskSimplePlayHandSignalAnim(signal->m_AnimationId, signal->m_AnimBlenDelta, (signed char)(signal->field_14 << 4) >> 7, 0));
            return sequence;
        }
    }
    return 0;
}

// 0x63acd0
CTask* CTaskComplexPlayHandSignalAnim::ControlSubTask(CPed*) {
    CTask* previous = m_pSubTask;
    if (field_14 & 8) {
        if (gStreamingInfo[0x18c].loadState == 1) {
            if (!(field_14 & 1)) {
                gModelInfos[0x18c]->AddRef();
                field_14 |= 1;
            }
        } else {
            RequestModel(0x18c, 8);
        }
        if (gStreamingInfo[0x18d].loadState == 1) {
            if (!(field_14 & 2)) {
                gModelInfos[0x18d]->AddRef();
                field_14 |= 2;
            }
        } else {
            RequestModel(0x18d, 8);
        }
    } else {
        if (gStreamingInfo[0x18a].loadState == 1) {
            if (!(field_14 & 1)) {
                gModelInfos[0x18a]->AddRef();
                field_14 |= 1;
            }
        } else {
            RequestModel(0x18a, 8);
        }
        if (gStreamingInfo[0x18b].loadState == 1) {
            if (!(field_14 & 2)) {
                gModelInfos[0x18b]->AddRef();
                field_14 |= 2;
            }
        } else {
            RequestModel(0x18b, 8);
        }
    }
    if ((field_14 & 1) && (field_14 & 2)) {
        int block = CTaskComplexPlayHandSignalAnim::ms_animBlock;
        if (block == -1) {
            block = CAnimManager::GetAnimationBlockIndex("ghands");
            CTaskComplexPlayHandSignalAnim::ms_animBlock = block;
        }
        if (gStreamingInfo[block + 25575].loadState == 1) {
            if (!(field_14 & 4)) {
                CAnimManager::AddAnimBlockRef(block);
                field_14 |= 4;
            }
        } else {
            RequestModel(block + 25575, 8);
        }
    }
    if ((field_14 & 4) && m_pSubTask->GetTaskType() == 203)
        return CreateSubTask(425);
    return previous;
}

// 0x63ae20
CTask* CTaskSimpleRunAnim::Clone() {
    const AnimCloneFlags& flags = *(const AnimCloneFlags*)&field_c;
    return new CTaskSimpleRunAnim(m_nAnimGroup, m_nAnimId, m_fBlendDelta, flags.holdLastFrame != 0);
}

// 0x63b120
CTask* CTaskSimplePlayHandSignalAnim::Clone() {
    const AnimCloneFlags& flags = *(const AnimCloneFlags*)&field_c;
    return new CTaskSimplePlayHandSignalAnim(m_PlayerIdlesAnimBlockId, m_AnimBlenDelta, m_DoUseFatHands,
                                             flags.holdLastFrame != 0);
}

// 0x63b1c0
CTask* CTaskComplexPlayHandSignalAnim::Clone() {
    return new CTaskComplexPlayHandSignalAnim(m_AnimationId, m_AnimBlenDelta);
}

// 0x63b230 target: ??_GCTaskSimpleAnim@@UAEPAXI@Z

// 0x63b3a0 target: ??_GCTaskSimpleRunTimedAnim@@UAEPAXI@Z

// 0x63b590 target: ??_GCTaskSimplePlayHandSignalAnim@@UAEPAXI@Z

// 0x63b5c0
bool CTaskSimplePlayHandSignalAnim::ProcessPed(CPed* actor) {
    CPed* ped = actor;
    if (gIkMgr.HasChain(1, ped))
        return true;
    if (field_c & 1)
        return true;
    if (!m_pAnim) {
        if (gNumTempObjects + 1 >= 0x96)
            return true;
        StartAnim(ped);
    }
    return ANIM_FLAGS(this).b0;
}

// 0x63b620
CTaskComplexPlayHandSignalAnim::~CTaskComplexPlayHandSignalAnim() {
    if (field_14 & 1) {
        if (field_14 & 8)
            gModelInfos[0x18c]->RemoveRef();
        else
            gModelInfos[0x18a]->RemoveRef();
    }
    if (field_14 & 2) {
        if (field_14 & 8)
            gModelInfos[0x18d]->RemoveRef();
        else
            gModelInfos[0x18b]->RemoveRef();
    }
    if (field_14 & 4) {
        CAnimManager::RemoveAnimBlockRef(CTaskComplexPlayHandSignalAnim::ms_animBlock);
    } else if (field_14 & 8) {
        if (gModelInfos[0x18c]->m_nRefCount == 0 || gModelInfos[0x18d]->m_nRefCount == 0) {
            int block = CTaskComplexPlayHandSignalAnim::ms_animBlock;
            if (block != -1 && (unsigned short)gAnimBlocks[block].refCnt == 0)
                StreamingRemoveModel(block + 25575);
        }
    } else {
        if (gModelInfos[0x18a]->m_nRefCount == 0 || gModelInfos[0x18b]->m_nRefCount == 0) {
            int block = CTaskComplexPlayHandSignalAnim::ms_animBlock;
            if (block != -1 && (unsigned short)gAnimBlocks[block].refCnt == 0)
                StreamingRemoveModel(block + 25575);
        }
    }
}

// 0x63b910 target: ??_GCTaskComplexPlayHandSignalAnim@@UAEPAXI@Z

// 0x63aed0
CTask* CTaskSimpleRunNamedAnim::Clone() {
    const AnimCloneFlags& flags = *(const AnimCloneFlags*)&field_c;
    return new CTaskSimpleRunNamedAnim(m_animName, m_animGroupName, this->m_animFlags, m_fBlendDelta, this->m_Time,
                                       flags.dontInterrupt != 0, flags.runInSequence != 0,
                                       flags.offsetAtEnd != 0, flags.holdLastFrame != 0);
}

// 0x63b260 target: ??_GCTaskSimpleRunAnim@@UAEPAXI@Z
// (deleting dtor: compiler-generated from the implicit ~CTaskSimpleRunAnim; no body here)

// the anim (+0x10 group, +0x14 id) blended in unless the clump already runs it; done (+0xc bit 0) by
// its finish callback (0x639f60)
// 0x63b290
bool CTaskSimpleRunAnim::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_c & 1)
        return true;
    if (!m_pAnim && !GetAssociation(ped->m_rwObject, m_nAnimId)) {
        CAnimBlendAssociation* a = CAnimManager::BlendAnimation(ped->m_rwObject, m_nAnimGroup, m_nAnimId, m_fBlendDelta);
        m_pAnim = a;
        a->SetFinishCallback(FinishRunAnimCB, this);
    }
    return ANIM_FLAGS(this).b0;
}

// 0x63b300
void CTaskSimpleRunNamedAnim::StartAnim(CPed* p) {
    CPed* ped = p;
    int t = this->m_Time;
    if (t >= 0) {
        this->m_Timer.start = gTimeMs;
        this->m_Timer.length = t;
        this->m_Timer.set = 1;
    }
    if (!(this->m_animFlags & 8))
        this->m_animFlags |= 4;
    CAnimBlendAssociation* a = CAnimManager::BlendAnimation(ped->m_rwObject, this->m_pAnimHierarchy, this->m_animFlags, m_fBlendDelta);
    m_pAnim = a;
    if (field_c & 0x20)
        a->SetFinishCallback(RunNamedAnimFinishCB, this);
    else if ((this->m_animFlags & 8) || (field_c & 0x10))
        a->SetFinishCallback(FinishRunAnimCB, this);
    else
        a->SetDeleteCallback(FinishRunAnimCB, this);
    this->m_nAnimId = m_pAnim->animId;
}

// the anim blended in (with the time at +0x20 started) unless the clump already runs it; the time
// out (+0x2c running, +0x2d restart, +0x24 start, +0x28 duration) aborts it through MakeAbortable
// 0x63b3d0
bool CTaskSimpleRunTimedAnim::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_c & 1)
        return true;
    if (this->field_24.IsOutOfTime())
        MakeAbortable(ped, 0, 0);
    if (!m_pAnim && !GetAssociation(ped->m_rwObject, this->m_animId)) {
        this->field_24.Set(gTimeMs, this->m_durationMs);
        m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, this->m_animGrpId, this->m_animId, this->m_blendDelta);
        m_pAnim->SetDeleteCallback(FinishRunAnimCB, this);
    }
    if (field_c & 1)
        return true;
    return false;
}

// 0x63b720 target: ??_GCTaskSimpleRunNamedAnim@@UAEPAXI@Z

// 0x63b750
bool CTaskSimpleRunNamedAnim::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_c & 0x40)
        OffsetPedPosition(ped);
    char c = field_c;
    if (c & 1) {
        if (!(c & 0x20)) {
            CAnimBlendAssociation* a = GetAssoc(ped->m_rwObject, 1, this->m_pAnimHierarchy);
            CVector bone(0.0f, 0.0f, 0.0f);
            ped->GetBonePosition(&bone, 3, 0);
            if (m_fBlendDelta > 100.0 && a) {
                CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                CVector diff;
                diff.x = pos->x - bone.x;
                diff.y = pos->y - bone.y;
                diff.z = pos->z - bone.z;
                if (sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) > 1.0f) {
                    a->flags |= 4;
                    a->blendDelta = (float)(m_fBlendDelta * -1.0);
                }
            }
        }
        return true;
    }
    CAnimBlendHierarchy* hier = this->m_pAnimHierarchy;
    if (!hier || !(intptr_t)hier->seqs)
        return true;
    if ((c & 2) && (!(this->m_animFlags & 8) || (this->m_animFlags & 2))) {
        ped->m_intelligence->GetEventGroup()->RemoveInvalidEvents(true);
        ped->m_intelligence->GetEventGroup()->Compact();
    }
    if (this->m_Timer.set && this->m_Timer.IsOutOfTime()) {
        if (this->m_animFlags & 8)
            MakeAbortable(ped, 0, 0);
        else {
            if (m_pAnim)
                m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            field_c |= 1;
            m_pAnim = 0;
            return true;
        }
    }
    if (!m_pAnim) {
        CAnimBlendAssociation* a = GetAssoc(ped->m_rwObject, 1, this->m_pAnimHierarchy);
        if (a && a->callbackData)
            return true;
        StartAnim(ped);
    }
    if (field_c & 1)
        return true;
    return false;
}

// 0x63a3e0
int CTaskSimpleRunAnimLoopedMiddle::GetTaskType() { return field_6c; }

// 0x63a020
void CTaskSimpleRunAnim::BlendInAnim(CPed* ped) {
    CAnimBlendAssociation* a = CAnimManager::BlendAnimation(ped->m_rwObject, m_nAnimGroup, m_nAnimId, m_fBlendDelta);
    m_pAnim = a;
    a->SetFinishCallback(FinishRunAnimCB, this);
}

// 0x63a180
void RunNamedAnimFinishCB(CAnimBlendAssociation* assoc, void* data) {
    CAnimBlendAssociation* param_1 = assoc;
    CTaskSimpleRunNamedAnim* param_2 = (CTaskSimpleRunNamedAnim*)data; // the finish callback's data: the task (0x63b300 passes this)
    CAnimBlendNode* iVar1;

    iVar1 = param_1->GetNode(0);
    iVar1->GetCurrentTranslation(&param_2->m_vecOffsetAtEnd.x, (float)0.0);
    param_2->field_c = param_2->field_c | 0x40;
    param_1->flags = param_1->flags | 0x2000;
    bool b = (param_1->flags >> 3) & 1; // a named bool: the original shifts the low flag byte (shr al,3; test al,1)
    if (!b && (param_1->callback != 2)) {
        param_1->SetDeleteCallback(FinishRunAnimCB, param_2);
        return;
    }
    param_2->field_c = param_2->field_c | 1;
    param_2->m_pAnim = 0;
    return;
}

// 0x63a330
void CTaskSimpleRunTimedAnim::BlendInAnim(CPed* ped) {
    CAnimBlendAssociation* a = CAnimManager::BlendAnimation(ped->m_rwObject, m_animGrpId, m_animId, m_blendDelta);
    m_pAnim = a;
    a->SetDeleteCallback(FinishRunAnimCB, this);
}

// 0x63a4e0
void CTaskSimpleRunAnimLoopedMiddle::BlendInAnim(CPed* ped) {
    CAnimBlendAssociation* a;
    if (anim_hierarchy)
        a = CAnimManager::BlendAnimation(ped->m_rwObject, (CAnimBlendHierarchy*)anim_hierarchy, field_18, blend_delta);
    else
        a = CAnimManager::BlendAnimation(ped->m_rwObject, field_10, anim_id, blend_delta);
    m_pAnim = a;
    a->SetFinishCallback(FinishRunAnimCB, this);
}

// 0x63b490 target: ??_GCTaskSimpleRunAnimLoopedMiddle@@UAEPAXI@Z

// 0x63a250 target: ??0CTaskSimpleRunTimedAnim@@QAE@HHMMHD@Z
CTaskSimpleRunTimedAnim::CTaskSimpleRunTimedAnim(int group, int id, float blend, float delta, int time, char flag)
    : CTaskSimpleAnim(flag), m_animGrpId(group), m_animId(id), m_blendDelta(blend), m_unused1(delta), m_durationMs(time), task_type(0x192) {}

// Each bit update. The timer fields are zeroed in the member-initialisation phase (the shared
// header's CTaskTimerData has no constructor, so the helper runs from the +0x6c initializer).
static inline unsigned short InitLoopTimer_63a370(CTaskTimerData& t, unsigned short v) {
    t.start = 0;
    t.length = 0;
    t.set = false;
    t.reset = false;
    return v;
}

// 0x63a370 target: ??0CTaskSimpleRunAnimLoopedMiddle@@QAE@HHMMMHD@Z
CTaskSimpleRunAnimLoopedMiddle::CTaskSimpleRunAnimLoopedMiddle(int group, int id, float blend, float delta, float d, int time, char flag)
    : CTaskSimpleAnim(flag), field_10(group), anim_id(id), blend_delta(blend),
      field_6c(InitLoopTimer_63a370(field_60, 0x1a8)) {
    field_4c = delta;
    field_50 = d;
    field_5c = time;
    anim_hierarchy = 0;
    field_18 = 0;
}

// the anim (re)started unless it runs (sic: when the clump's lookup by "id == 0" finds one it
// restarts too); then the window (+0x58 .. time-0x28) moves the anim to +0x54 and flags it
// 0x63b4c0
bool CTaskSimpleRunAnimLoopedMiddle::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_c & 1)
        return true;
    if (!m_pAnim || GetAssociation(ped->m_rwObject, anim_id == 0)) {
        BlendInAnim(ped);
        // Reference alias: its symbol key puts the x87 operands in the original's order.
        CTaskSimpleRunAnimLoopedMiddle& self = *this;
        field_54 = self.field_4c * self.m_pAnim->hier->totalTime;
        field_58 = self.field_50 * self.m_pAnim->hier->totalTime;
        field_60.start = gTimeMs;
        field_60.length = self.field_5c;
        field_60.set = true;
        return false;
    }
    if (field_60.set && field_60.IsOutOfTime())
        return false;
    CAnimBlendAssociation* a = m_pAnim;
    if (a && a->currentTime > field_58 && a->currentTime - a->timeStep <= field_58) {
        a->SetCurrentTime(field_54);
        m_pAnim->flags |= 1;
    }
    return false;
}

// Same timer zeroing in the shared constructor's member-initialisation phase (see 0x63a370).
static inline unsigned short InitLoopTimer_63a400(CTaskTimerData& t, unsigned short v) {
    t.start = 0;
    t.length = 0;
    t.set = false;
    t.reset = false;
    return v;
}

// 0x63a400 target: ??0CTaskSimpleRunAnimLoopedMiddle@@QAE@PBD0HMMMHD@Z
CTaskSimpleRunAnimLoopedMiddle::CTaskSimpleRunAnimLoopedMiddle(const char* name, const char* blockName, int a0,
                                                               float blend, float delta, float d, int time, char flag)
    : CTaskSimpleAnim(flag), field_18(a0), blend_delta(blend),
      field_6c(InitLoopTimer_63a400(field_60, 0x1a8)) {
    field_4c = delta;
    field_50 = d;
    field_5c = time;
    char c;
    const char* s = name;
    char* dst = anim_name;
    do {
        c = *s;
        *dst = c;
        dst++;
        s++;
    } while (c != 0);
    s = blockName;
    dst = block_name;
    do {
        c = *s;
        *dst = c;
        dst++;
        s++;
    } while (c != 0);
    anim_hierarchy = CAnimManager::GetAnimation(anim_name, CAnimManager::GetAnimationBlock(block_name));
    field_10 = 0;
    anim_id = 0xbf;
}

// 0x63af90
CTask* CTaskSimpleRunTimedAnim::Clone() {
    const AnimCloneFlags& flags = *(const AnimCloneFlags*)&field_c;
    return new CTaskSimpleRunTimedAnim(this->m_animGrpId, this->m_animId, this->m_blendDelta, this->m_unused1,
                                       this->m_durationMs, flags.holdLastFrame != 0);
}

// 0x63b020
CTask* CTaskSimpleRunAnimLoopedMiddle::Clone() {
    const AnimCloneFlags& flags = *(const AnimCloneFlags*)&field_c;
    if (this->anim_hierarchy)
        return new CTaskSimpleRunAnimLoopedMiddle(anim_name, block_name, this->field_18,
                                                  this->blend_delta, this->field_4c, this->field_50,
                                                  this->field_5c, flags.holdLastFrame != 0);
    return new CTaskSimpleRunAnimLoopedMiddle(this->field_10, this->anim_id, this->blend_delta,
                                              this->field_4c, this->field_50, this->field_5c,
                                              flags.holdLastFrame != 0);
}
