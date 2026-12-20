// Boundary: unproven: objmap low (object 0x6ad840-0x6b23a0, 22 floating functions before 0x6ae120). CTaskComplexPartner family, RTTI names. Named after the base class
// (CTaskComplexPartner, 15 functions). The run 0x6ae120-0x6b2336 also holds CTaskComplexBeInCouple, Chat, PartnerDeal,
// PartnerGreet, PartnerChat, PartnerShove, WaitForPed and WalkAlongsidePed. Slot names are placeholders.
#include "Maths.h"
#include <new>
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "IkMgr.h"
#include "tasks/TaskComplexSeekEntityXYOffset.h"
#include "TaskManager.h"
#include "Vector2D.h"
#include "PedIntelligence.h"
#include "EventGroup.h"
#include "Event.h"
#include "Entity.h"
#include "tasks/TaskComplexClasses.h"
#include "events/EventClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "InterestingEvents.h"
#include "Timer.h"
#include "AnimManager.h"
#include "AEPedSpeechAudioEntity.h"
#include "AEAudioUtility.h"
#include "AEPedSpeechState.h"
#include "StareAtPedHelpers.h"
#include "Streaming.h"
#include "TaskComplexWander.h"
#include "tasks/TaskPlaceholders.h"


// 0x6ae120
int CTaskComplexPartnerDeal::GetTaskType() { return 1202; }

// 0x6ae130
int CTaskComplexPartnerGreet::GetTaskType() { return 1203; }

// 0x6ae140
int CTaskComplexPartnerChat::GetTaskType() { return 1204; }

// 0x6ae1a0 target: ??0CTaskComplexPartner@@QAE@PBDPAVCPed@@_NM2DUCVector@@@Z
CTaskComplexPartner::CTaskComplexPartner(const char* name, CPed* partner, bool b58, float f3c, bool b5d, char b5b, CVector pt) {
    m_partner = partner;
    m_leadSpeaker = b58;
    m_distanceMultiplier = f3c;
    m_makePedAlwaysFacePartner = b5d;
    m_updateDirectionCount = b5b;
    m_point = pt;
    m_partnerState = 1;
    m_taskCompleted = 0;
    m_firstToTargetFlag = -1;
    m_requiredAnimsStreamedIn = 0;
    m_animBlockName[0] = 0;
    if (partner)
        partner->RegisterReference((CEntity**)&m_partner);
}

// 0x6af070
bool CTaskComplexPartnerChat::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (m_pSubTask->MakeAbortable(ped, priority, event)) {
        if (m_conversationEnabled && m_pedConversationLoaded) {
            EndConversation();
            m_pedConversationLoaded = 0;
        }
        return true;
    }
    return false;
}

// 0x6ae150
int CTaskComplexPartnerShove::GetTaskType() { return 1209; }

// 0x6ae180
void CTaskComplexPartner::DeadCode_6ae180(int a0, int a1, int a2) {
    CIntTriple* t = (CIntTriple*)field_14; // the name area read as three ints
    t->field_0 = a0;
    t->field_4 = a1;
    t->field_8 = a2;
}

// 0x6ae240
int CTaskComplexPartner::GetTaskType() { return 256; }

// 0x6ae250
CTask* CTaskComplexPartner::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    // the +0x74.. fields are the chat subclass's (task id 0x4b4 = CTaskComplexPartnerChat)
    CTaskComplexPartnerChat* q = (CTaskComplexPartnerChat*)this;
    if (m_leadSpeaker && this->m_taskId == 0x4b4 && q->m_conversationEnabled) {
        bool r = CAEPedSpeechAudioEntity::RequestPedConversation(ped, m_partner);
        if (!r) {
            if (q->field_75 == r)
                return 0;
            q->m_conversationEnabled = r;
        } else {
            q->m_pedConversationLoaded = 1;
        }
    }
    ped->StopHandSignalAnim();
    return new CTaskSimpleStandStill(50, 0, 0, 8.0f);
}

// the two meeting points (out1 for this ped, out2 for the partner): field_3c of the way from the ped to
// the partner, pushed apart (at most 11 tries, else field_5c set) until both are at least 0.7 away
// 0x6ae300
void CTaskComplexPartner::CalcTargetPositions(CPed* ped, CVector* out1, CVector* out2) {
    CVector pp = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
    CPed* partner = m_partner;
    CVector qp = *(partner->m_matrix ? &partner->m_matrix->pos : (CVector*)&partner->m_placement);
    CVector dir;
    dir.x = qp.x - pp.x;
    dir.y = qp.y - pp.y;
    dir.z = qp.z - pp.z;
    float f = m_distanceMultiplier;
    CVector mid;
    mid.x = pp.x + dir.x * f;
    mid.y = pp.y + dir.y * f;
    mid.z = pp.z + dir.z * f;
    dir.Normalise();
    if (GetTaskType() != 0x4b4) {
        bool done = false;
        int i = 0;
        do {
            if (i > 10) {
                m_taskCompleted = 1;
                return;
            }
            bool moved = false;
            float dx = mid.x - pp.x, dy = mid.y - pp.y;
            float len = sqrt(dx * dx + dy * dy);
            if (len < 0.7f) {
                moved = true;
                float t = (float)(0.75 - len);
                mid.x += dir.x * t;
                mid.y += dir.y * t;
                mid.z += dir.z * t;
            }
            dx = mid.x - qp.x;
            dy = mid.y - qp.y;
            len = sqrt(dx * dx + dy * dy);
            if (len < 0.7f) {
                float t = (float)(0.75 - len);
                mid.x -= dir.x * t;
                mid.y -= dir.y * t;
                mid.z -= dir.z * t;
            } else if (!moved)
                done = true;
            i++;
        } while (!done);
    }
    float hx = (float)(dir.x * 0.5), hy = (float)(dir.y * 0.5), hz = (float)(dir.z * 0.5);
    out1->x = mid.x - hx;
    out1->y = mid.y - hy;
    out1->z = mid.z - hz;
    out2->x = mid.x + hx;
    out2->y = mid.y + hy;
    out2->z = mid.z + hz;
}

// the partner's state (+0x59) in its own partner task, 0 when it has none
// 0x6ae610
int CTaskComplexPartner::GetPartnerState() {
    // Keep retail's read order: partner, its intelligence, then this task's ID.
    CPed* partner = m_partner;
    CPedIntelligence* intelligence = partner->m_intelligence;
    int taskId = m_taskId;
    CTask* t = (&intelligence->m_TaskMgr)->FindActiveTaskByType(taskId);
    return t ? ((CTaskComplexPartner*)t)->m_partnerState : 0;
}

// 0x6ae640
void CTaskComplexPartner::SetTargetPos(CVector* p0) { m_point = *p0; }

// 0x6ae680
void CTaskComplexPartner::StreamRequiredAnims() {
    if (m_requiredAnimsStreamedIn)
        return;
    if (strcmp(m_animBlockName, "")) {
        int i = CAnimManager::GetAnimationBlockIndex(m_animBlockName);
        if (gAnimBlocks[i].isLoaded != 1) {
            RequestModel(i + 25575, 8);
            return;
        }
        CAnimManager::AddAnimBlockRef(i);
    }
    m_requiredAnimsStreamedIn = 1;
}

// 0x6ae700
void CTaskComplexPartner::RemoveStreamedAnims() {
    if (!m_requiredAnimsStreamedIn)
        return;
    if (strcmp(m_animBlockName, ""))
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex(m_animBlockName));
    m_requiredAnimsStreamedIn = 0;
}

// 0x6ae760
CTask* CTaskComplexPartnerDeal::CreateFirstSubTask(CPed* p0) { return CTaskComplexPartner::CreateFirstSubTask(p0); }

// 0x6ae770
void CTaskComplexPartnerDeal::StreamRequiredAnims() {
    if (!m_requiredAnimsStreamedIn) {
        if (IsGangAnimBlockWanted()) {
            int i = CAnimManager::GetAnimationBlockIndex(m_animBlockName);
            if (gAnimBlocks[i].isLoaded != 1) {
                RequestModel(i + 25575, 8);
                return;
            }
            CAnimManager::AddAnimBlockRef(i);
            m_requiredAnimsStreamedIn = 1;
        }
    } else if (!IsGangAnimBlockWanted()) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex(m_animBlockName));
        m_requiredAnimsStreamedIn = 0;
    }
}

// 0x6ae7e0
CTaskComplexSequence* CTaskComplexPartnerDeal::GetPartnerSequence() {
    CTaskComplexSequence* seq = new CTaskComplexSequence();
    if (m_leadSpeaker) {
        seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_partner, 0.5f, 0.02f));
        seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x11f, 4.0f, 0));
    } else {
        seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_partner, 0.5f, 0.02f));
        seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x120, 4.0f, 0));
    }
    return seq;
}

// 0x6ae950
CTask* CTaskComplexPartnerGreet::CreateFirstSubTask(CPed* p0) { return CTaskComplexPartner::CreateFirstSubTask(p0); }

// 0x6ae960
void CTaskComplexPartnerGreet::StreamRequiredAnims() {
    if (!m_requiredAnimsStreamedIn) {
        if (IsGangAnimBlockWanted()) {
            int i = CAnimManager::GetAnimationBlockIndex(m_animBlockName);
            if (gAnimBlocks[i].isLoaded != 1) {
                RequestModel(i + 25575, 8);
                return;
            }
            CAnimManager::AddAnimBlockRef(i);
            m_requiredAnimsStreamedIn = 1;
        }
    } else if (!IsGangAnimBlockWanted()) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex(m_animBlockName));
        m_requiredAnimsStreamedIn = 0;
    }
}

// a random 3000..7000 ms
static inline int RandomChatTime_6ae() {
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    return 3000 - (int)(r * -4000.0);
}
// the greeting: turn to the partner, the greet anim of +0x74 (the second of style 2 for the one not
// leading, +0x58), a hand signal and chats with random pauses (a second exchange at random)
// 0x6ae9e0
CTaskComplexSequence* CTaskComplexPartnerGreet::GetPartnerSequence() {
    CTaskComplexSequence* seq = new CTaskComplexSequence();
    seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_partner, 0.5f, 0.001f));
    if (m_handShakeType == 0)
        seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x121, 4.0f, 0));
    else if (m_handShakeType == 1)
        seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x122, 4.0f, 0));
    else if (m_handShakeType == 2) {
        if (m_leadSpeaker)
            seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x123, 4.0f, 0));
        else
            seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x124, 4.0f, 0));
    } else if (m_handShakeType == 3)
        seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x125, 4.0f, 0));
    else if (m_handShakeType == 4)
        seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x126, 4.0f, 0));
    else if (m_handShakeType == 5)
        seq->AddTask(new CTaskSimpleRunAnim(0x34, 0x127, 4.0f, 0));
    int t0 = RandomChatTime_6ae();
    int t1 = RandomChatTime_6ae();
    int t2 = RandomChatTime_6ae();
    int t3 = RandomChatTime_6ae();
    bool more = rand() < 0x3fff;
    if (m_leadSpeaker) {
        seq->AddTask(new CTaskSimpleDoHandSignal());
        seq->AddTask(new CTaskSimpleStandStill(1000, false, false, 8.0f));
        seq->AddTask(new CTaskSimpleStandStill(t0, false, false, 8.0f));
        seq->AddTask(new CTaskSimpleChat(t1));
        if (more) {
            seq->AddTask(new CTaskSimpleStandStill(t2, false, false, 8.0f));
            seq->AddTask(new CTaskSimpleChat(t3));
        }
    } else {
        seq->AddTask(new CTaskSimpleStandStill(1000, false, false, 8.0f));
        seq->AddTask(new CTaskSimpleDoHandSignal());
        seq->AddTask(new CTaskSimpleChat(t0));
        seq->AddTask(new CTaskSimpleStandStill(t1, false, false, 8.0f));
        if (more) {
            seq->AddTask(new CTaskSimpleStandStill(t2, false, false, 8.0f));
            seq->AddTask(new CTaskSimpleChat(t3));
        }
    }
    return seq;
}

// 0x6af0c0
CTaskComplexChat::CTaskComplexChat(char first, CPed* partner, int a, short line) {
    m_IsChatter = first;
    m_ChatPartner = partner;
    m_Stage = a;
    speech_line = line;
    if (partner)
        partner->RegisterReference((CEntity**)&m_ChatPartner);
    field_1a = 0;
    frames_since_silent = 0;
}

// 0x6af140
int CTaskComplexChat::GetTaskType() { return 1218; }

// 0x6af150
CTaskComplexChat::~CTaskComplexChat() {
    if (m_ChatPartner) {
        m_ChatPartner->CleanUpOldReference((CEntity**)&m_ChatPartner);
        return;
    }
}

// 0x6af1b0
CTask* CTaskComplexChat::Clone() {
    CTaskComplexChat* t = new CTaskComplexChat(m_IsChatter, m_ChatPartner, m_Stage, speech_line);
    t->field_1a = field_1a; // sic: written even when the allocation failed
    return t;
}

// 0x6af260
CTask* CTaskComplexChat::CreateNextSubTask(CPed* p) { return 0; }

// slot 9: the speaker says its line (+0x18) and, for the lines 0xa4, 0xa7, 0xa8, plays one of the
// anims 0xa6-0xa8 (or a chat anim for 4 s), else a chat anim; the listener stands still
// 0x6af270
CTask* CTaskComplexChat::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_ChatPartner)
        return 0;
    if (m_IsChatter) {
        if (speech_line > -1)
            ped->Say(speech_line, 0, 1.0f, 0, 0, 0);
        gInterestingEvents.Add(1, ped);
        switch (speech_line) {
            case 0xa4:
            case 0xa7:
            case 0xa8: {
                float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
                int i = (int)(r * 3.0);
                if (i == 0)
                    return new CTaskSimpleRunAnim(0, 0xa6, 4.0f, 0);
                if (i == 1)
                    return new CTaskSimpleRunAnim(0, 0xa7, 4.0f, 0);
                if (i == 2)
                    return new CTaskSimpleRunAnim(0, 0xa8, 4.0f, 0);
                break;
            }
            default:
                return new CTaskSimpleChat(999999);
        }
    } else
        return new CTaskSimpleStandStill(999999, false, false, 8.0f);
    return new CTaskSimpleChat(4000);
}

// slot 10: done (+0x1a, then the sub task aborted) when the partner's chat is further on (+0x14) or
// both say the same side is done; the speaker is done once silent, and after 50 frames either way
// 0x6af4f0
CTask* CTaskComplexChat::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_ChatPartner)
        return 0;
    if (field_1a && m_pSubTask->MakeAbortable(ped, 1, 0))
        return 0;
    CTaskComplexChat* t = (CTaskComplexChat*)m_ChatPartner->m_intelligence->FindTaskInAnySlot(0x4c2);
    if (t) {
        if (t->m_Stage < m_Stage)
            field_1a = 1;
        if (!t->field_1a && m_IsChatter == t->m_IsChatter)
            field_1a = 1;
    }
    if (m_IsChatter && !ped->IsSpeaking()) {
        if (t && !t->field_1a && !t->m_IsChatter) {
            field_1a = 1;
            t->field_1a = 1;
        }
#ifdef GTA_PORT
        // Port: the silent-frame count ended the chat after 50 frames, 0.3 s at 165 fps (docs/fps T8). It counts
        // 30 fps ticks (every frame at 30 fps).
        if (Port30Tick())
            ++frames_since_silent;
        if (frames_since_silent > 50) {
#else
        if (++frames_since_silent > 50) {
#endif
            field_1a = 1;
            if (t)
                t->field_1a = 1;
        }
    }
    return m_pSubTask;
}

// 0x6af5b0
CTaskComplexSequence* CTaskComplexPartnerShove::GetPartnerSequence() {
    CTaskComplexSequence* seq = new CTaskComplexSequence();
    seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_partner, 0.5f, 0.001f));
    if (m_leadSpeaker)
        seq->AddTask(new CTaskSimpleRunAnim(0, 0xa4, 4.0f, 0));
    else
        seq->AddTask(new CTaskSimpleRunAnim(0, 0x8e, 4.0f, 0));
    return seq;
}

// 0x6af6d0
CTaskComplexWalkAlongsidePed::CTaskComplexWalkAlongsidePed(CPed* ped, float r)
    : m_TargetPed(ped), m_GiveUpDist(r), field_14(0.0f, 0.0f, 0.0f) {
    ((CEntity*)m_TargetPed)->RegisterReference((CEntity**)&m_TargetPed);
    m_GiveUpDist = r; // sic: stored twice
}

// 0x6af740
int CTaskComplexWalkAlongsidePed::GetTaskType() { return 1208; }

// 0x6af750
CTaskComplexWalkAlongsidePed::~CTaskComplexWalkAlongsidePed() {
    if (m_TargetPed) {
        ((CEntity*)m_TargetPed)->CleanUpOldReference((CEntity**)&m_TargetPed);
        return;
    }
}

// 0x6af7b0
bool CTaskComplexWalkAlongsidePed::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (m_pSubTask->MakeAbortable(a, b, c) != 0) return true;
    return false;
}

// 0x6af7e0
CTaskComplexWaitForPed::CTaskComplexWaitForPed(CPed* ped, float r, int time, char a) {
    m_TargetDist = r;
    m_WaitForPed = ped;
    m_Timeout = time;
    m_LookAtPed = a;
    m_WaitForPed->RegisterReference((CEntity**)&m_WaitForPed);
}

// 0x6af850
int CTaskComplexWaitForPed::GetTaskType() { return 1213; }

// 0x6af860
CTaskComplexWaitForPed::~CTaskComplexWaitForPed() {
    if (m_WaitForPed) {
        m_WaitForPed->CleanUpOldReference((CEntity**)&m_WaitForPed);
        return;
    }
}

// 0x6af8c0
bool CTaskComplexWaitForPed::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x6af8d0
CTask* CTaskComplexWaitForPed::CreateNextSubTask(CPed* p) { return 0; }

// 0x6af8e0
CTask* CTaskComplexWaitForPed::CreateFirstSubTask(CPed* p) {
    if (!m_WaitForPed)
        return 0;
    m_timer.Set(gTimeMs, m_Timeout);
    frame_counter = 0;
    return new CTaskSimpleStandStill(999999, false, false, 8.0f);
}

// slot 10: the ped waited for failing 0x5fbea0 (dead): a dead ped event (response 600) for the ped, 0;
// the timer (+0x1c) run out: 0; the ped within +0x10 of the other (or of its walk-alongside offset,
// sic: taken through this ped's matrix): 0; else, with +0x18, the heading towards it every 11th call
// 0x6af970
CTask* CTaskComplexWaitForPed::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_WaitForPed)
        return 0;
    if (!m_WaitForPed->IsAlive()) {
        CEventDeadPed ev(m_WaitForPed, 0, gTimeMs);
        ev.field_e = 600;
        ped->m_intelligence->AddEvent(&ev, false);
        return 0;
    }
    if (m_timer.IsOutOfTime())
        return 0;
    CVector d;
    CTaskComplexWalkAlongsidePed* t = (CTaskComplexWalkAlongsidePed*)m_WaitForPed->m_intelligence->FindTaskInAnySlot(0x4b8);
    if (t) {
        CVector off = t->field_14;
        CVector target;
        MultiplyMatrixWithVector(&target, ped->m_matrix, &off);
        CEntity* o = (CEntity*)m_WaitForPed;
        CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        d.x = target.x - op->x;
        d.y = target.y - op->y;
        d.z = target.z - op->z;
    } else {
        CEntity* o = (CEntity*)m_WaitForPed;
        CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        d.x = pp->x - op->x;
        d.y = pp->y - op->y;
        d.z = pp->z - op->z;
    }
    float d2 = d.y * d.y + d.x * d.x + d.z * d.z;
    if (m_TargetDist * m_TargetDist > d2)
        return 0;
    if (m_LookAtPed && !frame_counter) {
        CEntity* o = (CEntity*)m_WaitForPed;
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        d.x = op->x - pp->x;
        d.y = op->y - pp->y;
        float a = GetRadianAngleBetweenPoints(d.x, d.y, 0.0f, 0.0f);
        ped->m_fAimingRotation = LimitAngle(a);
    }
    if (++frame_counter > 10)
        frame_counter = 0;
    return m_pSubTask;
}

// 0x6afbb0
CTaskComplexBeInCouple::CTaskComplexBeInCouple(CPed* p, char a, char b, char c, float r) {
    m_Partner = p;
    m_IsLeader = a;
    field_15 = b;
    field_16 = c;
    m_GiveUpDist = r;
    m_PrevSide = 0;
    if (p)
        p->RegisterReference((CEntity**)&m_Partner);
}

// 0x6b0f20 target: ??_GCTaskComplexWaitForPed@@UAEPAXI@Z

// 0x6b1000
// Events of types 9, 0x1f and 0xf reach the partner's event group too (with the byte at +0xc
// cleared for the add, then restored); the ped's IK chains 0 and 1 stop either way.
bool CTaskComplexBeInCouple::MakeAbortable(CPed* a, int b, CEvent* c) {
    CEvent* e = c;
    if (m_Partner && e && e->HasEditableResponse()) {
        CEventEditableResponse* eb = (CEventEditableResponse*)e;
        bool saved = eb->m_bAddToEventGroup;
        eb->m_bAddToEventGroup = 0;
        if (e->GetEventType() == 9 || e->GetEventType() == 0x1f || e->GetEventType() == 0xf)
            m_Partner->m_intelligence->GetEventGroup()->Add(e, false);
        eb->m_bAddToEventGroup = saved;
    }
    AbortArmIK(a);
    return true;
}

// 0x6afc30
int CTaskComplexBeInCouple::GetTaskType() { return 1215; }

// 0x6afc40
CTaskComplexBeInCouple::~CTaskComplexBeInCouple() {
    if (m_Partner) {
        m_Partner->CleanUpOldReference((CEntity**)&m_Partner);
        return;
    }
}

// 0x6afca0
CTask* CTaskComplexBeInCouple::CreateFirstSubTask(CPed* p) { return CreateNextSubTask(p); }

// 0x6afcb0
void CTaskComplexBeInCouple::AbortArmIK(CPed* ped) {
    if (gIkMgr.HasChain(0, ped))
        gIkMgr.AbortPointArm(0, ped, 250);
    if (gIkMgr.HasChain(1, ped))
        gIkMgr.AbortPointArm(1, ped, 250);
}

// 0x6afd10
int CTaskComplexBeInCouple::GetPartnerSide(CPed* ped) {
    CEntity* p = (CEntity*)m_Partner;
    CVector r = p->m_matrix->right;
    CVector* pp = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
    float d = pp->y * r.y + pp->x * r.x + pp->z * r.z;
    d = -d;
    CVector* mp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float v = mp->y * r.y + mp->x * r.x + mp->z * r.z;
    v = v + d;
    if (v >= 0.0f)
        return 1;
    return 2;
}

// 0x6afdc0
CTask* CTaskComplexWalkAlongsidePed::Clone() { return new CTaskComplexWalkAlongsidePed(m_TargetPed, m_GiveUpDist); }

// 0x6afe50
CTask* CTaskComplexWaitForPed::Clone() { return new CTaskComplexWaitForPed(m_WaitForPed, m_TargetDist, m_Timeout, m_LookAtPed); }

// 0x6aff00
CTask* CTaskComplexBeInCouple::Clone() { return new CTaskComplexBeInCouple(m_Partner, m_IsLeader, field_15, field_16, m_GiveUpDist); }

// 0x6affa0
CTaskComplexPartner::~CTaskComplexPartner() {
    if (m_partner)
        m_partner->CleanUpOldReference((CEntity**)&m_partner);
    if (m_requiredAnimsStreamedIn) {
        if (strcmp(m_animBlockName, ""))
            CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex(m_animBlockName));
        m_requiredAnimsStreamedIn = 0;
    }
}

// the state machine: 1 go to the meeting point (field_58: computed by 0x6ae300), 2/3 walk there and
// turn to the partner, 4/5 wait for the partner (5 lines the two up 1 apart, or with !field_5d puts the
// ped on a wander when the partner is done), 6 the derived class's next sub task (field_5b times)
// 0x6b0050
CTask* CTaskComplexPartner::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CPed* partner = m_partner;
    CTask* t;
    if (!partner || !(t = (&partner->m_intelligence->m_TaskMgr)->FindActiveTaskByType(m_taskId)) || ((CTaskComplexPartner*)t)->m_partner != ped)
        return 0;
    char st = m_partnerState;
    if (st == 6) {
        if (!m_requiredAnimsStreamedIn || !m_updateDirectionCount)
            return 0;
        m_updateDirectionCount--;
        return (CTask*)GetPartnerSequence();
    }
    if (st == 5) {
        if (!m_makePedAlwaysFacePartner) {
            if (GetPartnerState() >= 5) {
                CTask* cur = ped->m_intelligence->m_TaskMgr.primary[4];
                if (cur && cur->GetTaskType() == 0x390 && !cur->GetSubTask()) {
                    CVector a, b;
                    CVector* f1 = ped->GetForward(&a);
                    CVector* f2 = ped->GetForward(&b);
                    unsigned char dir = GetNodeHeadingFromVector(-f1->x, -f2->y);
                    CTaskComplexWanderStandard* w = new CTaskComplexWanderStandard(4, dir, 1);
                    w->SetMinNextScanTime(gTimeMs + gNoScanTimeOffset);
                    (&ped->m_intelligence->m_TaskMgr)->SetTask(w, 4, 0);
                }
                m_partnerState = 6;
            }
            goto standstill;
        }
        if (m_firstToTargetFlag == 1) {
            if (GetPartnerState() == 6)
                m_partnerState = 6;
            goto standstill;
        }
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float px = pp->x, py = pp->y;
        CVector* qp = partner->m_matrix ? &partner->m_matrix->pos : (CVector*)&partner->m_placement;
        float qx = qp->x, qy = qp->y;
        CVector2D d;
        d.x = px - qx;
        d.y = py - qy;
        float len = d.Magnitude();
        if (len > (double)0.99f && len < 1.01f) {
            m_partnerState = 6;
            goto standstill;
        }
        d.Normalise();
        d.x = d.x + qx - px;
        d.y = d.y + qy - py;
        if (d.Magnitude() > 0.02f) {
            d.Normalise();
            d.x = (float)(d.x * (double)0.02f);
            d.y = (float)(d.y * (double)0.02f);
        }
        CMatrix* mat = ped->m_matrix;
        CVector right = mat->right, fwd = mat->up;
        ped->m_fAnimMovingShiftLocalX = d.x * right.x + d.y * right.y;
        ped->m_fAnimMovingShiftLocalY = d.x * fwd.x + d.y * fwd.y;
        goto standstill;
    }
    if (st == 4) {
        int ps = GetPartnerState();
        if (ps == 4 || ps == 5) {
            if (m_firstToTargetFlag == -1)
                m_firstToTargetFlag = 0;
            CTaskComplexPartner* pt = (CTaskComplexPartner*)(&partner->m_intelligence->m_TaskMgr)->FindActiveTaskByType(m_taskId);
            if (pt->m_firstToTargetFlag == -1)
                pt->m_firstToTargetFlag = 1;
            m_partnerState = 5;
        } else {
            if (m_firstToTargetFlag == -1)
                m_firstToTargetFlag = 1;
            CTaskComplexPartner* pt = (CTaskComplexPartner*)(&partner->m_intelligence->m_TaskMgr)->FindActiveTaskByType(m_taskId);
            if (pt->m_firstToTargetFlag == -1)
                pt->m_firstToTargetFlag = 0;
            pt->m_point = this->m_targetPoint;
        }
        goto standstill;
    }
    if (st == 3) {
        if (m_pSubTask->GetTaskType() == 0x387) {
            return new CTaskComplexTurnToFaceEntityOrCoord(m_partner, 0.5f, 0.2f);
        }
        if (m_pSubTask->GetTaskType() != 0x398)
            return 0;
        m_partnerState = 4;
        goto standstill;
    }
    if (st == 2) {
        if (m_pSubTask->GetTaskType() != 0xcb)
            return 0;
        if (m_point.x == 0.0f && m_point.y == 0.0f)
            goto standstill;
        m_partnerState = 3;
        field_70 = 0;
        return new CTaskComplexGoToPointAndStandStill(4, &m_point, 0.1f, 0.0f, 0, 1);
    }
    if (st == 1) {
        if (m_pSubTask->GetTaskType() != 0xcb)
            return 0;
        if (m_leadSpeaker) {
            CalcTargetPositions(ped, &m_point, &m_targetPoint);
            CTaskComplexPartner* pt = (CTaskComplexPartner*)(&partner->m_intelligence->m_TaskMgr)->FindActiveTaskByType(m_taskId);
            pt->m_point = this->m_targetPoint;
        }
        m_partnerState = 2;
        goto standstill;
    }
    return 0;
    // one new + one StandStill ctor for every path above (the original shares one tail)
standstill:
    return (CTask*)new CTaskSimpleStandStill(50, 0, 0, 8.0f);
}

// 0x6b0670
CTask* CTaskComplexPartner::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (m_partnerState > 1 || !m_partner || m_taskCompleted) {
        CTask* t;
        if (!m_partner || !(t = m_partner->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(m_taskId)) || ((CTaskComplexPartner*)t)->m_partner != ped || m_taskCompleted) {
            if (m_pSubTask->MakeAbortable(ped, 1, 0))
                return 0;
        }
    }
    if (m_pSubTask->GetTaskType() == 0x387) {
#ifdef GTA_PORT
        // Port: the walk-to-meet timeout counted frames (docs/fps T2); counted on 30 fps ticks.
        if (Port30Tick())
            ++field_70;
        if (field_70 > 150 && m_pSubTask->MakeAbortable(ped, 1, 0))
            return 0;
#else
        if (++field_70 > 150 && m_pSubTask->MakeAbortable(ped, 1, 0))
            return 0;
#endif
    }
    ped->ReleaseHeldEntity(1);
    StreamRequiredAnims();
    if (gIkMgr.IsLooking(ped))
        gIkMgr.AbortLookAt(ped, 500);
    return m_pSubTask;
}


// 0x6b0740 target: ??0CTaskComplexPartnerDeal@@QAE@PBDPAVCPed@@_NMUCVector@@@Z
__declspec(noinline) CTaskComplexPartnerDeal::CTaskComplexPartnerDeal(const char* name, CPed* partner,
                                                                      bool lead, float distance, CVector point)
    : CTaskComplexPartner(name, partner, lead, distance, true, 1, point) {
    m_taskId = 1202;
    memcpy(m_animBlockName, "gangs", 6);
}

// 0x6b07f0
CTaskComplexPartnerDeal::~CTaskComplexPartnerDeal() {}

// 0x6b0800
CTaskComplexPartnerGreet::CTaskComplexPartnerGreet(const char* name, CPed* partner, bool b58, float f3c, int a74, CVector pt)
    : CTaskComplexPartner(name, partner, b58, f3c, 1, 1, pt) {
    m_handShakeType = a74;
    m_taskId = 0x4b3;
    strcpy(m_animBlockName, "gangs");
}

// 0x6b08b0
CTaskComplexPartnerGreet::~CTaskComplexPartnerGreet() {}

// 0x6b08c0
CTaskComplexPartnerChat::CTaskComplexPartnerChat(const char* name, CPed* partner, bool b58, float f3c, int b5b, bool b74, bool b75, CVector pt)
    : CTaskComplexPartner(name, partner, b58, f3c, false, b5b, pt) {
    m_taskId = 0x4b4;
    m_pedConversationLoaded = 0;
    m_conversationEnabled = b74;
    if (b74)
        m_updateDirectionCount = 4;
    field_75 = b75;
    strcpy(field_14, name);
}

// 0x6b0980
CTaskComplexPartnerChat::~CTaskComplexPartnerChat() {
    if (m_conversationEnabled && m_pedConversationLoaded)
        EndConversation();
}

// the next exchange (+0x5b counts down): turn to the partner, then with a conversation (+0x74, the
// leader's +0x74 for the other) the two chats of the exchange's line pair (the last one resets +0x5b),
// else a chat anim and a stand still for random times (from the position and +0x5b)
// 0x6b09e0
CTaskComplexSequence* CTaskComplexPartnerChat::GetPartnerSequence() {
    CTaskComplexSequence* seq = new CTaskComplexSequence();
    seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord(m_partner, 0.5f, 0.001f));
    int h = (int)(m_updateDirectionCount * 16 + m_point.x + m_point.y + m_point.z) & 0x7f;
    float f = (float)(h * 0.0078125);
    float g = 1.0f - f;
    int t0 = (int)(f * 3000.0 + 3500.0);
    int t1 = (int)(g * 3000.0 + 3500.0);
    if (!m_leadSpeaker)
        m_conversationEnabled = ((CTaskComplexPartnerChat*)m_partner->m_intelligence->FindTaskInAnySlot(0x4b4))->m_conversationEnabled;
    if (m_conversationEnabled) {
        int k = m_updateDirectionCount;
        int l0 = (unsigned short)gConversationLines[3 - k][0];
        int l1 = (unsigned short)gConversationLines[3 - k][1];
        if (3 - k == gConversationExchanges)
            m_updateDirectionCount = 0;
        if (m_leadSpeaker) {
            seq->AddTask(new CTaskComplexChat(1, m_partner, m_updateDirectionCount, l0));
            seq->AddTask(new CTaskComplexChat(0, m_partner, m_updateDirectionCount, l0));
        } else {
            seq->AddTask(new CTaskComplexChat(0, m_partner, m_updateDirectionCount, l1));
            seq->AddTask(new CTaskComplexChat(1, m_partner, m_updateDirectionCount, l1));
        }
    } else if (m_leadSpeaker) {
        seq->AddTask(new CTaskSimpleChat(t0));
        seq->AddTask(new CTaskSimpleStandStill(t1, false, false, 8.0f));
    } else {
        seq->AddTask(new CTaskSimpleStandStill(t0, false, false, 8.0f));
        seq->AddTask(new CTaskSimpleChat(t1));
    }
    return seq;
}

// 0x6b0d90 target: ??_GCTaskComplexChat@@UAEPAXI@Z

// 0x6b0e00
// The base ctor is inlined here without its b5d argument (the original stores 0 at +0x5d).
CTaskComplexPartnerShove::CTaskComplexPartnerShove(const char* name, CPed* partner, bool b58, float f3c, int b5b, CVector pt)
    : CTaskComplexPartner(name, partner, b58, f3c, false, b5b, pt) {
    m_updateDirectionCount = b5b;
    m_taskId = 1209;
}

// 0x6b0eb0 target: ??_GCTaskComplexWalkAlongsidePed@@UAEPAXI@Z

// 0x6b0f90 target: ??_GCTaskComplexBeInCouple@@UAEPAXI@Z

// no partner: the IK chains stopped; else a standard wander (CTaskComplexWanderStandard's ctor
// inlined) when +0x14, or a walk alongside the partner
// This unit inlines the ctor (0x493dd0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexWanderStandard::CTaskComplexWanderStandard(int a, char b, char c) : CTaskComplexWander(a, b, c, 0.5f) {
    this->min_next_scan_time = 0;
}

static __forceinline unsigned char RandomDir_6b10() {
    unsigned char dir = (unsigned char)((float)((rand() & 0xffff) * 3.0517578125e-05) * 8.0f);
    return dir;
}
// 0x6b10c0
CTask* CTaskComplexBeInCouple::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CTaskComplexBeInCouple* v = this;
    if (!m_Partner) {
        v->AbortArmIK(ped);
        return 0;
    }
    if (m_IsLeader) {
        v->AbortArmIK(ped);
        return new CTaskComplexWanderStandard(4, RandomDir_6b10(), 1);
    }
    v->AbortArmIK(ped);
    return new CTaskComplexWalkAlongsidePed(m_Partner, m_GiveUpDist);
}

// slot 10: the couple's partner must hold a 0x4bf task naming this ped (on the same side, +0x14) and
// both a 0x4bf; within +0x18 the arm of the ped's side points at the midpoint (+0x15, under 1.5 m),
// the follower waits (0x6af7e0) beyond 2 m, and (+0x16) both look at each other now and then
// 0x6b1230
CTask* CTaskComplexBeInCouple::ControlSubTask(CPed* pPed) {
    if (!m_Partner || !m_Partner->IsAlive()) {
        AbortArmIK(pPed);
        return 0;
    }

    bool endTask = false;
    if (m_IsLeader) {
        CTaskComplexBeInCouple* pTask = (CTaskComplexBeInCouple*)m_Partner->GetIntelligence()->FindTaskInAnySlot(0x4bf);
        if (!pTask || pTask->m_IsLeader || pTask->m_Partner != pPed) {
            endTask = true;
        }
    } else {
        CTaskComplexBeInCouple* pTask = (CTaskComplexBeInCouple*)m_Partner->GetIntelligence()->FindTaskInAnySlot(0x4bf);
        if (!pTask || !pTask->m_IsLeader || pTask->m_Partner != pPed) {
            endTask = true;
        }
    }

    if (endTask) {
        AbortArmIK(pPed);
        return 0;
    }

    CTaskComplexBeInCouple* pMyActiveTask =
        (CTaskComplexBeInCouple*)pPed->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x4bf);
    CTaskComplexBeInCouple* pTheirActiveTask =
        (CTaskComplexBeInCouple*)m_Partner->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x4bf);

    int currSide = GetPartnerSide(pPed);

    if (!m_IsLeader) {
        CTaskComplexWalkAlongsidePed* pWalkAlongsidePedTask =
            (CTaskComplexWalkAlongsidePed*)pPed->GetIntelligence()->FindTaskInAnySlot(0x4b8);
        if (pWalkAlongsidePedTask) {
            float fOffset = 1.05f;
            if (currSide == 2) {
                pWalkAlongsidePedTask->field_14 = CVector(-fOffset, 0.0f, 0.0f);
            } else {
                pWalkAlongsidePedTask->field_14 = CVector(fOffset, 0.0f, 0.0f);
            }
        }
    }

    CVector pedToTarget;
    pedToTarget = *PLACEABLE_POS(m_Partner) - *PLACEABLE_POS(pPed);
    pedToTarget.z = 0.0f;
    float pedPedDistSqr = pedToTarget.MagnitudeSqr();

    if (pedPedDistSqr > m_GiveUpDist * m_GiveUpDist || !pMyActiveTask || !pTheirActiveTask) {
        AbortArmIK(pPed);
        return 0;
    }

    if (pedPedDistSqr > 4.0f && m_IsLeader) {
        AbortArmIK(pPed);
        CTaskComplexWaitForPed* pTaskWait = (CTaskComplexWaitForPed*)pPed->GetIntelligence()->FindTaskInAnySlot(0x4bd);
        if (!pTaskWait) {
            return new CTaskComplexWaitForPed(m_Partner, 0.75f, 20000, false);
        }
    }

    if (field_15) {
        CVector half = pedToTarget * 0.5f;
        CVector handPos = *PLACEABLE_POS(pPed) + half;

        if (pedPedDistSqr < 2.25f) {
            if (currSide != (unsigned char)m_PrevSide) {
                AbortArmIK(pPed);
            }

            if (currSide == 2) {
                gIkMgr.PointArm("CTaskComplexBeInCouple", 0, pPed, 0, -1, &handPos, 0.5f, 250, 30.0f);
                m_PrevSide = 2;
            } else if (currSide == 1) {
                gIkMgr.PointArm("CTaskComplexBeInCouple", 1, pPed, 0, -1, &handPos, 0.5f, 250, 30.0f);
                m_PrevSide = 1;
            }
        } else {
            AbortArmIK(pPed);
        }
    }

    if (field_16) {
#ifdef GTA_PORT
        // Port: the look-at chances were rolled every frame (docs/fps T10). They roll on 30 fps ticks only (every
        // frame at 30 fps); no RandomRange call on the other frames.
        if (!gIkMgr.IsLooking(pPed) && Port30Tick()) {
#else
        if (!gIkMgr.IsLooking(pPed)) {
#endif
            if (RandomRange(0, 100) > 80) {
                int time = RandomRange(2000, 4000);
                gIkMgr.LookAt("TaskBeInCouple", pPed, m_Partner, time, 5, 0, false, 0.25f, 500, 3, false);
            }
        }

#ifdef GTA_PORT
        // Port: per-frame chance, rolled on 30 fps ticks only (docs/fps T10).
        if (!gIkMgr.IsLooking(m_Partner) && Port30Tick()) {
#else
        if (!gIkMgr.IsLooking(m_Partner)) {
#endif
            if (RandomRange(0, 100) > 80) {
                int time = RandomRange(2000, 4000);
                gIkMgr.LookAt("TaskBeInCouple", m_Partner, pPed, time, 5, 0, false, 0.25f, 500, 3, false);
            }
        }
    }

    return m_pSubTask;
}

// 0x6b16e0
CTask* CTaskComplexPartnerDeal::Clone() {
    return new CTaskComplexPartnerDeal(field_14, m_partner, m_leadSpeaker, m_distanceMultiplier, m_point);
}

// 0x6b1770
CTask* CTaskComplexPartnerGreet::Clone() {
    return new CTaskComplexPartnerGreet(field_14, m_partner, m_leadSpeaker, m_distanceMultiplier, m_handShakeType, m_point);
}

// 0x6b1800
CTask* CTaskComplexPartnerChat::Clone() {
    // Retail sign-extends the stored byte before forwarding it to the constructor.
    return new CTaskComplexPartnerChat(field_14, m_partner, m_leadSpeaker, m_distanceMultiplier, (int)(signed char)m_updateDirectionCount, m_conversationEnabled, field_75, m_point);
}

// 0x6b18a0
CTask* CTaskComplexPartnerShove::Clone() {
    return new CTaskComplexPartnerShove(field_14, m_partner, m_leadSpeaker, m_distanceMultiplier, m_updateDirectionCount, m_point);
}

// 0x6b1930 target: ??_GCTaskComplexPartner@@UAEPAXI@Z

// 0x6b1960 target: ??_GCTaskComplexPartnerDeal@@UAEPAXI@Z

// 0x6b1990 target: ??_GCTaskComplexPartnerGreet@@UAEPAXI@Z

// 0x6b19c0 target: ??_GCTaskComplexPartnerChat@@UAEPAXI@Z

// a seek of the ped walked with, offset by +0x14 (sic: written even when the allocation failed)
static __forceinline CTask* NewSeek_6b1(CTaskComplexWalkAlongsidePed* t) {
    CTaskComplexSeekEntityXYOffset* s = new CTaskComplexSeekEntityXYOffset((CEntity*)t->m_TargetPed, 50000, 1000, 0.5f, 5.0f, 2.0f, 0, 0);
    CVector tmp = t->field_14;
    CVector* dst = &s->calc.offset;
    *dst = tmp;
    s->bit3 = true;
    s->moveState = 7;
    return (CTask*)s;
}

// 0x6b1a60 target: ?CreateSubTask@CTaskComplexWalkAlongsidePed@@QAEPAVCTask@@HPAVCPed@@@Z
CTask* CTaskComplexWalkAlongsidePed::CreateSubTask(int type, CPed* p) {
    CPed* ped = p;
    CTask* result = 0;
    if (type == 0x2c0)
        result = new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
    else if (type == 0x38b)
        result = NewSeek_6b1(this);
    else if (type == 0xcb)
        result = new CTaskSimpleStandStill(10, 0, 0, 8.0f);
    return result;
}

static inline float GetSpeed_6b1(CAnimBlendAssociation* anim) { return anim->speed; }

// slot 10: no ped: the subtask aborted; out of range (+0x10): 0; seeking (0x38b): the seek offset
// (+0x14), the go-to (0x384) target ahead / behind adjusted, the two walk anims sped up / slowed down to
// keep level (flag 0x10000 of +0x478 while so), and a stand still once close enough
// 0x6b1bc0
CTask* CTaskComplexWalkAlongsidePed::ControlSubTask(CPed* pPed) {
    if (!m_TargetPed) {
        if (m_pSubTask->MakeAbortable(pPed, 1, 0)) {
            return 0;
        }
        return m_pSubTask;
    }

    CAnimBlendAssociation* pAnim = GetAssociation(pPed->m_rwObject, 0);
    CAnimBlendAssociation* pTargetAnim = GetAssociation(m_TargetPed->m_rwObject, 0);

    int eTargetMoveState = m_TargetPed->GetIntelligence()->GetMoveStateFromGoToTask();
    bool bTargetIsMoving = eTargetMoveState == 4 || eTargetMoveState == 6 || eTargetMoveState == 7;

    // Assign the difference into the offset-sized local before flattening it (0x6b1ca4).
    CVector vDiff;
    vDiff = *PLACEABLE_POS(m_TargetPed) - *PLACEABLE_POS(pPed);
    vDiff.z = 0.0f;

    float fDistSqr = vDiff.MagnitudeSqr();
    if (fDistSqr > m_GiveUpDist * m_GiveUpDist) {
        return 0;
    }

    bool bFiddledWithAnimSpeed = false;
    bool bFiddledWithTargetPedAnimSpeed = false;

    if (m_pSubTask->GetTaskType() == 0x38b) {
        bool bStuck = pPed->GetIntelligence()->m_AnotherStaticCounter > 8;

        CTaskComplexSeekEntityXYOffset* pSeekEntityTask = (CTaskComplexSeekEntityXYOffset*)m_pSubTask;
        CEntitySeekPosCalculatorXYOffset* xyoffset = &pSeekEntityTask->calc;
        CVector offset = field_14;
        xyoffset->offset = offset;
        pSeekEntityTask->radius3 = 3.0f;

        CTaskComplexFollowNodeRoute* pTaskNodeRoute =
            (CTaskComplexFollowNodeRoute*)pPed->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x38a);
        CTaskSimpleGoTo* pTaskGoToPoint =
            (CTaskSimpleGoTo*)pPed->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x384);

        if (pTaskGoToPoint && !pTaskNodeRoute) {
            CVector vTarget = *m_TargetPed->m_matrix * field_14;
            CVector vGotoTargetDiff = vTarget - *PLACEABLE_POS(pPed);
            vGotoTargetDiff.z = 0.0f;

            const float fDistToExtendTargetSqr = 2.0f;
            const float fDistToSlowDownSqr = 0.0625f;
            const float fDistToSpeedUpSqr = 0.0625f;

#ifdef GTA_PORT
            // Port: the walk-anim speed changed by 0.0125 a frame, 5.5x faster at 165 fps (docs/fps T17). The step is
            // scaled to the 30 fps step (0.0125 at 30 fps or slower).
            const float fSpeedInc = 0.0125f * PortK();
#else
            const float fSpeedInc = 0.0125f;
#endif
            const float fSpeedEqual = 0.013f;
            const float fMinSpeed = 0.85f;
            const float fMaxSpeed = 1.25f;

            if (bTargetIsMoving) {
                // Keep this matrix local for the original register allocation across the speed changes.
                CMatrix* mat = m_TargetPed->m_matrix;
                float plane_d = -DotProduct(vTarget, mat->up);
                float fDistInFront = DotProduct(*PLACEABLE_POS(pPed), m_TargetPed->m_matrix->up) + plane_d;
                float fSpeed, fDesiredSpeed;

                if (fDistInFront < 0.0f) {
                    float fGotoTargetDistSqr = vGotoTargetDiff.MagnitudeSqr();

                    if (pAnim && fGotoTargetDistSqr < fDistToExtendTargetSqr) {
                        CMatrix* m = m_TargetPed->m_matrix;
                        vTarget += m->up * 2.0f;
                    }

                    if (pAnim && fGotoTargetDistSqr < fDistToSlowDownSqr) {
                        fSpeed = GetSpeed_6b1(pAnim);
                        pAnim->speed = Max(fMinSpeed, fSpeed - fSpeedInc);
                        bFiddledWithAnimSpeed = true;
                        if (pTargetAnim) {
                            fSpeed = GetSpeed_6b1(pTargetAnim);
                            pTargetAnim->speed = Min(fMaxSpeed, fSpeed + fSpeedInc);
                            bFiddledWithTargetPedAnimSpeed = true;
                        }
                    } else if (pAnim && fGotoTargetDistSqr > fDistToSpeedUpSqr) {
                        fSpeed = GetSpeed_6b1(pAnim);
                        pAnim->speed = Min(fMaxSpeed, fSpeed + fSpeedInc);
                        bFiddledWithAnimSpeed = true;
                        if (pTargetAnim) {
                            fSpeed = GetSpeed_6b1(pTargetAnim);
                            pTargetAnim->speed = Max(fMinSpeed, fSpeed - fSpeedInc);
                            bFiddledWithTargetPedAnimSpeed = true;
                        }
                    } else if (pAnim) {
                        fSpeed = pAnim->speed;
                        pPed->SetMoveAnimSpeed(pAnim);
                        fDesiredSpeed = pAnim->speed;
                        if (!AreAudioFloatsEqual(fSpeed, fDesiredSpeed, fSpeedEqual)) {
                            if (fSpeed > fDesiredSpeed) {
                                fSpeed -= fSpeedInc;
                            } else {
                                fSpeed += fSpeedInc;
                            }
                        }
                        pAnim->speed = (fSpeed);
                        bFiddledWithAnimSpeed = true;

                        if (pTargetAnim) {
                            fSpeed = pTargetAnim->speed;
                            m_TargetPed->SetMoveAnimSpeed(pTargetAnim);
                            fDesiredSpeed = pTargetAnim->speed;
                            if (!AreAudioFloatsEqual(fSpeed, fDesiredSpeed, fSpeedEqual)) {
                                if (fSpeed > fDesiredSpeed) {
                                    fSpeed -= fSpeedInc;
                                } else {
                                    fSpeed += fSpeedInc;
                                }
                            }
                            pTargetAnim->speed = (fSpeed);
                            bFiddledWithTargetPedAnimSpeed = true;
                        }
                    }
                }
            }

            pTaskGoToPoint->SetTargetAndRadius(&vTarget, CTaskSimpleGoTo::ms_fTargetRadius, false);
        }

        if (bStuck && fDistSqr < 4.0f) {
            if (m_pSubTask->MakeAbortable(pPed, 1, 0)) {
                field_14 = vDiff;
                return CreateSubTask(0xcb, pPed);
            }
        }
    }

    pPed->bMoveAnimSpeedHasBeenSetByTask = bFiddledWithAnimSpeed;
    m_TargetPed->bMoveAnimSpeedHasBeenSetByTask = bFiddledWithTargetPedAnimSpeed;

    return m_pSubTask;
}

static inline CTask* CreateSubTask_6b2190(CTaskComplexWalkAlongsidePed* t, int type, CPed* ped) {
    switch (type) {
        case 0x2c0:
            return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
        case 0x38b:
            return NewSeek_6b1(t);
        case 0xcb:
            return new CTaskSimpleStandStill(10, 0, 0, 8.0f);
    }
    return 0;
}

// 0x6b2190
CTask* CTaskComplexWalkAlongsidePed::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_TargetPed)
        return 0;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
        return CreateSubTask(0x2c0, ped);
    return CreateSubTask_6b2190(this, 0x38b, ped);
}

// 0x6b2280
CTask* CTaskComplexWalkAlongsidePed::CreateNextSubTask(CPed* p) {
    if (!m_TargetPed)
        return 0;
    CTask* result = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xcb:
        case 0x2c0:
            result = CreateSubTask(0x38b, p);
            break;
        case 0x38b:
            result = new CTaskSimpleStandStill(10, 0, 0, 8.0f);
            break;
    }
    return result;
}

// 0x6ae160
CIntTriple CTaskComplexPartner::GetNamePrefix() {
    return *(CIntTriple*)field_14;
}

// 0x6ae660
void CTaskComplexPartner::SetFirstToTargetFlag(unsigned char p0) {
    if (m_firstToTargetFlag == -1)
        m_firstToTargetFlag = p0;
}


// 0x6b1a30 target: ??_GCTaskComplexPartnerShove@@UAEPAXI@Z

// 0x6ae5d0
bool CTaskComplexPartner::IsPairedWithPed(CPed* a0) {
    if (m_partner) {
        CTaskComplexPartner* task = (CTaskComplexPartner*)m_partner->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(m_taskId);
        if (task) {
            CPed* p = task->m_partner;
            if (p == a0)
                return true;
        }
    }
    return false;
}
