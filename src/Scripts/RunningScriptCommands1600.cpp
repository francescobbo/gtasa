// 0x4986a0-0x49ccaf: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Maths.h"
#include "ScriptParam.h"
#include "RunningScript.h"
#include "Pickups.h"
#include "rw_min.h"
#include "VehicleModelInfo.h"
#include "Fx.h"
#include "Pools.h"
#include "MissionCleanup.h"
#include "PedIntelligence.h"
#include "Ped.h"
#include "Matrix.h"
#include "AEAudioPlatform.h"
#include "Entity.h"
#include "Task.h"
#include <new>
#include "PedAttractorManager.h"
#include "IkMgr.h"
#include "Sequence.h"
#include "Camera.h"
#include "PlayerInfo.h"
#include "Automobile.h"
#include "Weapon.h"
#include "PedGroup.h"
#include "PlayerPedData.h"
#include "FxManager.h"
#include <math.h>
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "tasks/TaskComplexClasses.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
#include "DataGlobals.h"
#include "ScriptModelList.h"
#include "TheScriptsData.h"
#include "CShortArrayHolder.h"
#include "TheScripts.h"
#include "PedRelations.h"
#include "PedTypes.h"
#include "Stats.h"
#include "Streaming.h"
#include "World.h"
#include "PedIntelligenceProcess.h"
#include "RunningScriptCommands1400.h"
#include "ScriptSearchLights.h"

CPedAttractorManager* GetPedAttractorManager();                                                              // 0x608cd0
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset> CSeekRadiusAngle_4986; // vtable 0x8a3c4c

static int PedHandle_1600(CPed* ped) { // the pool handle of a ped: flags byte + slot << 8 (inlined in the original)
    return gPedPool->GetRef(ped);
}

static float Rad_1600(float deg) { return (float)((double)deg * PI / 180.0); } // degrees -> radians as the original

// 0x499ad0
char CRunningScript::ProcessCommands1600To1699(int command) {
    char fxName[0x20];
    CPhysical* attachedTo;
    CFxSystem* attachedFx;
    switch (command) {
        case 0x642: { // condition: ped (handle, -1: any) uses the script attractor (index)
            CollectParameters(2);
            int h = gScriptParams[0].iParam;
            unsigned i = GetActualScriptThingIndex(gScriptParams[1].iParam, 6);
            char r = 0;
            if (i <= 0x3f) {
                CPed* user = GetPedAttractorManager()->GetPedUsingEffect((C2dEffectAttractor*)gScriptAttractors[i], 0);
                if (h == -1)
                    r = user != 0;
                else
                    r = gPedPool->GetAtRef(h) == user;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x643: { // set sequence to repeat (handle, flag): stored on the open sequence, as in the original
            CollectParameters(2);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 4);
            if (i <= 0x3f)
                gSequences[gOpenSequence].m_RepeatMode = gScriptParams[1].iParam;
            return 0;
        }
        case 0x646: { // ped (handle) intelligence +0x10 +0x10 when 0x625070(ped, 0x618), else -1
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            int r = -1;
            if (GetScriptedTaskStatus(ped, 0x618))
                r = ((CTaskComplexUseSequence*)ped->m_intelligence->m_TaskMgr.primary[3])->field_10; // the 0x618 task (slot 3) is CTaskComplexUseSequence (opcode 0x618 installs it)
            gScriptParams[0].iParam = r;
            StoreParameters(1);
            return 0;
        }
        case 0x647: { // clear look at (ped, -1: the open sequence)
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            if (h != -1) {
                CPed* ped = gPedPool->GetAtRef(h);
                if (gIkMgr.IsLooking(ped))
                    gIkMgr.AbortLookAt(ped, 500);
            } else {
                CTaskSimpleClearLookAt* t = new CTaskSimpleClearLookAt();
                gSequences[gOpenSequence].AddTask((CTask*)t);
            }
            return 0;
        }
        case 0x648: { // ped (handle) intelligence +0xcc = float
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            ped->m_intelligence->m_FollowNodeThresholdDistance = gScriptParams[1].fParam;
            return 0;
        }
        case 0x64a:
        case 0x64d:
        case 0x651:
        case 0x659:
        case 0x65a:
        case 0x666:
        case 0x66f:
        case 0x670:
        case 0x671:
        case 0x675:
        case 0x678:
        case 0x68f:
        case 0x69c:
        case 0x69d:
        case 0x69e:
        case 0x69f:
        case 0x6a0:
        case 0x6a1:
            return 0;
        case 0x64b: { // create script fx (name, x, y, z, flag)
            ReadTextLabel(fxName, 0x20);
            CollectParameters(4);
            GetActualScriptThingIndex(PeekIntParam(), 1); // sic: the result is unused
            float x = gScriptParams[0].fParam;
            float y = gScriptParams[1].fParam;
            float z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            CVector pos = CVector(x, y, z);
            CFxSystem* fx = gFxManager.CreateFxSystemByName(fxName, &pos, 0, gScriptParams[3].iParam != 0);
            if (fx) {
                int h = GetScriptFxHandle(fx);
                gScriptParams[0].iParam = h;
                if (missionCleanup)
                    MissionCleanUp.Add(h, 4);
            } else
                gScriptParams[0].iParam = -1;
            StoreParameters(1);
            return 0;
        }
        case 0x64c:
        case 0x64e:
        case 0x650: { // script fx (handle): play / stop / kill (and free)
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            int i = GetActualScriptThingIndex(h, 1);
            if (i < 0 || !gScriptFx[i].m_pFxSystem)
                return 0;
            CFxSystem* fx = (CFxSystem*)gScriptFx[i].m_pFxSystem;
            if (command == 0x64c)
                fx->Play();
            else if (command == 0x64e)
                fx->Stop();
            else {
                fx->Kill();
                CTheScripts::RemoveScriptEffectSystem(h);
                if (missionCleanup)
                    MissionCleanUp.Remove(h, 4);
            }
            return 0;
        }
        case 0x64f: { // script fx (handle): play, then kill (and free)
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            int i = GetActualScriptThingIndex(h, 1);
            if (i < 0 || !gScriptFx[i].m_pFxSystem)
                return 0;
            ((CFxSystem*)gScriptFx[i].m_pFxSystem)->PlayAndKill();
            CTheScripts::RemoveScriptEffectSystem(h);
            if (missionCleanup)
                MissionCleanUp.Remove(h, 4);
            return 0;
        }
        case 0x652: // get int stat
            CollectParameters(1);
            gScriptParams[0].iParam = (int)GetStatValue((unsigned short)gScriptParams[0].iParam);
            StoreParameters(1);
            return 0;
        case 0x653: // get float stat
            CollectParameters(1);
            gScriptParams[0].fParam = GetStatValue((unsigned short)gScriptParams[0].iParam);
            StoreParameters(1);
            return 0;
        case 0x654: { // object (handle) flag 0x20000000 at +0x40
            CollectParameters(2);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                o->m_physicalFlags |= 0x20000000;
            else
                o->m_physicalFlags &= 0xdfffffff;
            return 0;
        }
        case 0x655: { // ped (handle, -1: the open sequence) looks at object (handle) for time (-1: 20000, -2: forever)
            CollectParameters(3);
            int time = gScriptParams[2].iParam;
            int ped = gScriptParams[0].iParam;
            int oh = gScriptParams[1].iParam;
            if (time == -1)
                time = 20000;
            else if (time == -2)
                time = 0x7fffffff;
            CCutsceneObject* o = gObjectPool->GetAtRef(oh);
            if (ped != -1) {
                gIkMgr.LookAt("COMMAND_TASK_LOOK_AT_OBJECT", gPedPool->GetAtRef(ped), (CEntity*)o, time, -1, 0, false, 0.25f, 500, 6, 1);
            } else {
                CVector zero = CVector(0.0f, 0.0f, 0.0f);
                CTaskSimpleTriggerLookAt* t = new CTaskSimpleTriggerLookAt((CEntity*)o, time, -1, zero, 1, 0.25f, 1000, 3);
                gSequences[gOpenSequence].AddTask((CTask*)t);
            }
            return 0;
        }
        case 0x656: { // limit angle to 0..360
            CollectParameters(1);
            float a = gScriptParams[0].fParam;
            while (a < 0.0f)
                a = (float)(a + 360.0);
            while (a > 360.0f)
                a = (float)(a - 360.0);
            gScriptParams[0].fParam = a;
            StoreParameters(1);
            return 0;
        }
        case 0x657: { // open car door (vehicle, door) unless it is missing / already damaged
            CollectParameters(2);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            int door = gScriptParams[1].iParam;
            int k = CDamageManager::GetCarNodeIndexFromDoor(door);
            if (!v->IsDoorMissing(door) && ((CAutomobile*)v)->m_aCarNodes[k] != 0)
                v->OpenDoor(0, k, door, 1.0f, true);
            return 0;
        }
        case 0x65b: { // pickup (handle) coordinates (0, 0, -100 when stale)
            CollectParameters(1);
            int i = CPickups::GetActualPickupIndex(gScriptParams[0].iParam);
            CVector p = CVector(0.0f, 0.0f, -100.0f);
            if (i != -1) {
                p = gPickups[i].GetPosn();
            }
            gScriptParams[0].fParam = p.x;
            gScriptParams[1].fParam = p.y;
            gScriptParams[2].fParam = p.z;
            StoreParameters(3);
            return 0;
        }
        case 0x65c: { // remove decision maker
            CollectParameters(1);
            int h = gScriptParams[0].iParam;
            int i = GetActualScriptThingIndex(h, 7);
            if ((unsigned)i <= 0x13 && gScriptModels.Remove(h, 3, this))
                RemoveDecisionMaker(i);
            if (missionCleanup)
                MissionCleanUp.Remove(h, 9);
            return 0;
        }
        case 0x65f:
        case 0x660:
        case 0x65d: { // (debug: global var, label; ignored)
            GetIndexOfGlobalVariable();
            char s[0x28];
            ReadTextLabel(s, 0x28);
            return 0;
        }
        case 0x65e: // (debug: global var, label; ignored)
            GetIndexOfGlobalVariable();
            {
                char s[0x28];
                ReadTextLabel(s, 0x28);
            }
            return 0;
        case 0x661:
        case 0x662: { // (debug text, ignored)
            char text[0x28];
            ReadTextLabel(text, 0x28);
            return 0;
        }
        case 0x663: { // (debug: label, value; ignored)
            char s[0x28];
            ReadTextLabel(s, 0x28);
            CollectParameters(1);
            return 0;
        }
        case 0x664: { // (debug: label, value; ignored)
            char s[0x28];
            ReadTextLabel(s, 0x28);
            CollectParameters(1);
            return 0;
        }
        case 0x665: // ped (handle) model
            CollectParameters(1);
            gScriptParams[0].iParam = gPedPool->GetAtRef(gScriptParams[0].iParam)->m_modelIndex;
            StoreParameters(1);
            return 0;
        case 0x667: { // task 0x63eff0 (ped, x, y, z, time)
            CollectParameters(5);
            int ped = gScriptParams[0].iParam;
            float pos[3] = {gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam};
            CTaskSimpleGunControl* t = new CTaskSimpleGunControl(0, (CVector*)pos, (CVector*)0, (unsigned char)0, (short)500, gScriptParams[4].iParam);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x668: { // ped (handle, -1: the open sequence) throws / aims at (x, y, z), time
            CollectParameters(5);
            CVector pos = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            int h = gScriptParams[0].iParam;
            CTaskSimple* t = 0;
            if (h != -1) {
                CPed* ped = gPedPool->GetAtRef(h);
                int type = ped->m_weapons[ped->m_currentWeaponSlot].type;
                CWeaponInfo* wi = GetWeaponInfo(type, 1);
                if (wi->flags >> 8 & 1) { // the weapon throws
                    t = new CTaskSimpleThrowControl(0, &pos);
                }
            }
            if (!t) {
                t = new CTaskSimpleGunControl(0, &pos, (CVector*)0, (unsigned char)3, (short)5, gScriptParams[4].iParam);
            }
            GivePedScriptedTask(h, ((void*)t), command);
            return 0;
        }
        case 0x669: // attach effect to ped
            ReadTextLabel(fxName, 0x20);
            CollectParameters(5);
            GetActualScriptThingIndex(PeekIntParam(), 1); // sic: the result is unused
            attachedTo = (CPhysical*)gPedPool->GetAtRef(gScriptParams[0].iParam);
        attachEffect: {
            float x = gScriptParams[1].fParam;
            float y = gScriptParams[2].fParam;
            float z = gScriptParams[3].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            CVector pos(x, y, z);
            attachedFx = 0;
            if (!attachedTo->m_rwObject) {
                attachedTo->CreateRwObject();
            } else {
                RwMatrix* m = &attachedTo->m_rwObject->parent->modelling;
                if (m)
                    attachedFx = gFxManager.CreateFxSystemByName(fxName, &pos, m, gScriptParams[4].iParam != 0);
            }
            goto storeEffect;
        }
        case 0x66a: // attach effect to ped with direction
            ReadTextLabel(fxName, 0x20);
            CollectParameters(8);
            GetActualScriptThingIndex(PeekIntParam(), 1); // sic: the result is unused
            attachedTo = (CPhysical*)gPedPool->GetAtRef(gScriptParams[0].iParam);
        attachDirectedEffect: {
            float x = gScriptParams[1].fParam;
            float y = gScriptParams[2].fParam;
            float z = gScriptParams[3].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            CVector pos(x, y, z);
            CVector dir(gScriptParams[4].fParam, gScriptParams[5].fParam, gScriptParams[6].fParam);
            RwMatrix mat;
            gFx.CreateMatFromVec(&mat, &pos, &dir);
            attachedFx = 0;
            if (!attachedTo->m_rwObject) {
                attachedTo->CreateRwObject();
            } else {
                RwMatrix* m = &attachedTo->m_rwObject->parent->modelling;
                if (m)
                    attachedFx = gFxManager.Func_4b11a0(fxName, &mat, m, gScriptParams[7].iParam != 0);
            }
        }
        storeEffect:
            if (attachedFx) {
                int h = GetScriptFxHandle(attachedFx);
                gScriptParams[0].iParam = h;
                if (missionCleanup)
                    MissionCleanUp.Add(h, 4);
            } else
                gScriptParams[0].iParam = -1;
            StoreParameters(1);
            return 0;
        case 0x66b: // attach effect to vehicle
            ReadTextLabel(fxName, 0x20);
            CollectParameters(5);
            GetActualScriptThingIndex(PeekIntParam(), 1); // sic: the result is unused
            attachedTo = (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            goto attachEffect;
        case 0x66c: // attach effect to vehicle with direction
            ReadTextLabel(fxName, 0x20);
            CollectParameters(8);
            GetActualScriptThingIndex(PeekIntParam(), 1); // sic: the result is unused
            attachedTo = (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            goto attachDirectedEffect;
        case 0x66d: // attach effect to object
            ReadTextLabel(fxName, 0x20);
            CollectParameters(5);
            GetActualScriptThingIndex(PeekIntParam(), 1); // sic: the result is unused
            attachedTo = (CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            goto attachEffect;
        case 0x66e: // attach effect to object with direction
            ReadTextLabel(fxName, 0x20);
            CollectParameters(8);
            GetActualScriptThingIndex(PeekIntParam(), 1); // sic: the result is unused
            attachedTo = (CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            goto attachDirectedEffect;
        case 0x672: { // task 0x641bc0 (ped, vehicle)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexDestroyCar* t = new CTaskComplexDestroyCar((CVehicle*)v, 0, 0, 0);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x673: { // task 0x679c40 (ped, x, y, side): the direction (x, y, 0) normalised
            CollectParameters(4);
            CVector dir = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, 0.0f);
            int ped = gScriptParams[0].iParam;
            dir.Normalise();
            CTaskComplexEvasiveDiveAndGetUp* t = new CTaskComplexEvasiveDiveAndGetUp(0, gScriptParams[3].iParam, dir, true);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x674: { // set car model number plate (model, plate; '_' -> ' ')
            CollectParameters(1);
            char plate[9];
            ReadTextLabel(plate, 9);
            for (int i = 0; i < 8; i++)
                if (plate[i] == '_' || plate[i] == 0)
                    plate[i] = ' ';
            CBaseModelInfo* mi = gModelInfos[gScriptParams[0].iParam];
            plate[8] = 0;
            if (!mi)
                return 0;
            if (mi->GetModelType() == 6 && ((CVehicleModelInfo*)mi)->m_pPlateMaterial)
                ((CVehicleModelInfo*)mi)->SetCustomCarPlateText(plate);
            return 0;
        }
        case 0x676: { // task 0x660a30 (ped, vehicle)
            CollectParameters(2);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexShuffleSeats* t = new CTaskComplexShuffleSeats((CVehicle*)v);
            GivePedScriptedTask(gScriptParams[0].iParam, ((void*)t), command);
            return 0;
        }
        case 0x677: { // task chat with char (ped, partner ped, flag, flag)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam;
            CPed* partner = gPedPool->GetAtRef(gScriptParams[1].iParam);
            char f = gScriptParams[2].iParam != 0;
            int c = gScriptParams[3].iParam != 0 ? -1 : 4;
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            CTaskComplexPartnerChat* t = new CTaskComplexPartnerChat("COMMAND_TASK_CHAT_WITH_CHAR", partner, f, 0.5f, c, 1, 1, zero);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x679: { // camera: attach to vehicle (vehicle, offset xyz, look-at xyz, float, short)
            CollectParameters(9);
            CVector off = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVector look = CVector(gScriptParams[4].fParam, gScriptParams[5].fParam, gScriptParams[6].fParam);
            gCamera.TakeControlAttachToEntity(0, gVehiclePool->GetAtRef(gScriptParams[0].iParam), &off.x, &look.x, gScriptParams[7].fParam, (unsigned short)gScriptParams[8].iParam, 1);
            return 0;
        }
        case 0x67a: { // camera: vehicle (handle) to vehicle (handle) (offset xyz, float, short)
            CollectParameters(7);
            CVector off = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVector unused = CVector(0.0f, 0.0f, 0.0f); // sic: the original passes an unwritten local
            gCamera.TakeControlAttachToEntity(gVehiclePool->GetAtRef(gScriptParams[4].iParam), gVehiclePool->GetAtRef(gScriptParams[0].iParam), &off.x, &unused.x, gScriptParams[5].fParam, (unsigned short)gScriptParams[6].iParam, 1);
            return 0;
        }
        case 0x67b: { // attach camera
            CollectParameters(7);
            CVector a(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVector b(0.0f, 0.0f, 0.0f); // Steam passes an unwritten local here
            CVehicle* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[4].iParam);
            gCamera.TakeControlAttachToEntity(ped, veh, &a.x, &b.x, gScriptParams[5].fParam, (unsigned short)gScriptParams[6].iParam, 1);
            return 0;
        }
        case 0x67c: { // attach camera
            CollectParameters(9);
            CVector a(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVector b(gScriptParams[4].fParam, gScriptParams[5].fParam, gScriptParams[6].fParam);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            gCamera.TakeControlAttachToEntity(0, ped, &a.x, &b.x, gScriptParams[7].fParam, (unsigned short)gScriptParams[8].iParam, 1);
            return 0;
        }
        case 0x67d: { // camera: attach to a ped (handle), looking from a vehicle (handle) (offset xyz, float, short)
            CollectParameters(7);
            CVector off = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVector unused = CVector(0.0f, 0.0f, 0.0f); // sic: the original passes an unwritten local
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            gCamera.TakeControlAttachToEntity(gVehiclePool->GetAtRef(gScriptParams[4].iParam), ped, &off.x, &unused.x, gScriptParams[5].fParam, (unsigned short)gScriptParams[6].iParam, 1);
            return 0;
        }
        case 0x67e: { // attach camera
            CollectParameters(7);
            CVector a(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            CVector b(0.0f, 0.0f, 0.0f); // Steam passes an unwritten local here
            CPed* p0 = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CPed* p4 = gPedPool->GetAtRef(gScriptParams[4].iParam);
            gCamera.TakeControlAttachToEntity(p4, p0, &a.x, &b.x, gScriptParams[5].fParam, (unsigned short)gScriptParams[6].iParam, 1);
            return 0;
        }
        case 0x67f: { // car flag bits 3..4 at +0x4a8 (vehicle, value)
            CollectParameters(2);
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            veh->m_bombFlags ^= ((char)(gScriptParams[1].iParam << 3) ^ (char)veh->m_bombFlags) & 0x18;
            return 0;
        }
        case 0x680: { // script attractor record (index) stores a value
            CollectParameters(2);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 6);
            if (i <= 0x3f)
                gScriptedUserLists[i].AddPedType(gScriptParams[1].iParam);
            return 0;
        }
        case 0x681:
        case 0x69a:
        case 0x69b: { // attach an object (handle) to a vehicle / object / ped (handle) (offset xyz, rotation xyz in degrees)
            CollectParameters(8);
            CPhysical* obj = (CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam);
            CPhysical* to = command == 0x681   ? (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[1].iParam)
                          : command == 0x69a ? (CPhysical*)gObjectPool->GetAtRef(gScriptParams[1].iParam)
                                             : (CPhysical*)gPedPool->GetAtRef(gScriptParams[1].iParam);
            float ox = gScriptParams[2].fParam, oy = gScriptParams[3].fParam, oz = gScriptParams[4].fParam;
            float rx = Rad_1600(gScriptParams[5].fParam);
            float ry = Rad_1600(gScriptParams[6].fParam);
            float rz = Rad_1600(gScriptParams[7].fParam);
            obj->AttachToEntity(to, ox, oy, oz, rx, ry, rz);
            return 0;
        }
        case 0x682:
        case 0x684: { // detach an object / vehicle (handle) from its entity (x, y, z, push) when it is attached (+0xfc)
            CollectParameters(5);
            CPhysical* e = command == 0x682 ? (CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam) : (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float x = gScriptParams[1].fParam;
            float y = gScriptParams[2].fParam;
            float z = gScriptParams[3].fParam;
            y = (float)(y * -1.0);
            if (e && e->m_attachedTo)
                e->DetachFromEntityWithPush(Rad_1600(x), Rad_1600(y), z, gScriptParams[4].iParam != 0);
            return 0;
        }
        case 0x683: { // attach a vehicle (handle) to a vehicle (handle) (offset xyz, rotation xyz in degrees; offset x <= -999.9: keep the relative position)
            CollectParameters(8);
            CPhysical* veh = (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CPhysical* to = (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            float ox = gScriptParams[2].fParam, oy = gScriptParams[3].fParam, oz = gScriptParams[4].fParam;
            float rx = Rad_1600(gScriptParams[5].fParam);
            float ry = Rad_1600(gScriptParams[6].fParam);
            float rz = Rad_1600(gScriptParams[7].fParam);
            if (ox <= (double)-999.9f)
                veh->AttachToEntityKeeping(to, 0, 0);
            else
                veh->AttachToEntity(to, ox, oy, oz, rx, ry, rz);
            return 0;
        }
        case 0x685:
        case 0x686: { // condition: object / vehicle (handle) +0xfc set
            CollectParameters(1);
            CPhysical* e = command == 0x685 ? (CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam) : (CPhysical*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            UpdateCompareFlag(e && e->m_attachedTo);
            return 0;
        }
        case 0x687: // clear char tasks
            CollectParameters(1);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->m_intelligence->ClearTasks(true, true);
            return 0;
        case 0x688: { // toggle ped threat scanner (ped, -1: the open sequence; three flags)
            CollectParameters(4);
            int h = gScriptParams[0].iParam;
            bool a = gScriptParams[1].iParam != 0, b = gScriptParams[2].iParam != 0, c = gScriptParams[3].iParam != 0;
            if (h != -1) {
                CPed* ped = gPedPool->GetAtRef(h);
                CTaskSimpleTogglePedThreatScanner t(a, b, c);
                t.ProcessPed(ped);
            } else {
                CTaskSimpleTogglePedThreatScanner* t = new CTaskSimpleTogglePedThreatScanner(a, b, c);
                gSequences[gOpenSequence].AddTask((CTask*)t);
            }
            return 0;
        }
        case 0x689:
        case 0x697: { // vehicle (handle) door / panel (index) breaks off (flag)
            CollectParameters(3);
            CAutomobile* veh = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            bool f = gScriptParams[2].iParam != 0;
            int i = gScriptParams[1].iParam;
            if (command == 0x689)
                veh->PopDoor(CDamageManager::GetCarNodeIndexFromDoor(i), i, f);
            else
                veh->PopPanel(CDamageManager::GetCarNodeIndexFromPanel(i), i, f);
            return 0;
        }
        case 0x68a:
        case 0x698: { // vehicle (handle) door / panel (index) (damage state)
            CollectParameters(2);
            CAutomobile* veh = (CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            int i = gScriptParams[1].iParam;
            if (command == 0x68a)
                veh->FixDoor(CDamageManager::GetCarNodeIndexFromDoor(i), i);
            else
                veh->FixPanel(CDamageManager::GetCarNodeIndexFromPanel(i), i);
            return 0;
        }
        case 0x68b: { // vehicle (handle): everyone in it leaves (the driver at once, passengers staggered)
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (veh->m_driver) {
                CTaskComplexLeaveAnyCar* t = new CTaskComplexLeaveAnyCar(0, true, false);
                GivePedScriptedTask(PedHandle_1600(veh->m_driver), ((void*)t), command);
            }
            for (int i = 0; i < veh->m_nMaxPassengers; i++) {
                CPed* p = veh->m_passengers[i];
                if (p) {
                    int delay = RandomRange(-250, 250) + i * 500 + 500;
                    CTaskComplexLeaveAnyCar* t = new CTaskComplexLeaveAnyCar(delay, true, false);
                    GivePedScriptedTask(PedHandle_1600(p), ((void*)t), command);
                }
            }
            return 0;
        }
        case 0x68c: { // condition: player (index) ped +0x71c set
            CollectParameters(1);
            CPlayerPed* ped = gPlayerInfos[gScriptParams[0].iParam].m_ped;
            UpdateCompareFlag(((CPed*)ped)->m_pTargetedObject != 0);
            return 0;
        }
        case 0x68d:
        case 0x68e: { // active camera source / source + front
            float* s = &gCamera.m_cams[gCamera.m_nActiveCam].m_vecSource.x;
            float* f = &gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.x;
            if (command == 0x68d) {
                gScriptParams[0].fParam = s[0];
                gScriptParams[1].fParam = s[1];
                gScriptParams[2].fParam = s[2];
            } else {
                gScriptParams[0].fParam = f[0] + s[0];
                gScriptParams[1].fParam = f[1] + s[1];
                gScriptParams[2].fParam = f[2] + s[2];
            }
            StoreParameters(3);
            return 0;
        }
        case 0x699: { // vehicle (handle) func 0x6d12b0 (wheel)
            CollectParameters(2);
            ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->FixTyre(gScriptParams[1].iParam);
            return 0;
        }
        case 0x6a2: { // vehicle (handle) move speed * 50 (+0x44)
            CollectParameters(1);
            float* v = &gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_vecMoveSpeed.x;
            float x = v[0], y = v[1], z = v[2];
            gScriptParams[0].fParam = (float)(x * 50.0);
            gScriptParams[1].fParam = (float)(y * 50.0);
            gScriptParams[2].fParam = (float)(z * 50.0);
            StoreParameters(3);
            return 0;
        }
        case 0x6a3: { // vehicle (handle) float at +0x8c
            CollectParameters(1);
            gScriptParams[0].fParam = gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_mass;
            StoreParameters(1);
            return 0;
        }
    }
    return -1;
}
