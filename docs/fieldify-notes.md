- CTaskComplexFleeShooting+0x51 done (field_51). Other 11 no-field sites are placeholder structs / a vtable store: need real types (Phase 3), not fields.

## Task A (verify of e6a4283..df63880), 2026-12-03
rename.py --baseline at e6a4283, --verify at df63880: 14207 functions, 55 changed, 10 gained MATCH, 0 lost MATCH.
Two drafts dropped a lot, neither is a field-campaign regression:
- 0x6564b0 35.0% -> 17.3% (163b -> 196b): the integrator's commit 9147ef3 replaced the draft by a real body
  (CTaskSimpleIKLookAt::Func_6564b0, 0x635b80/ba0/bc0 chain). A rewrite, not a rename.
- 0x6a94c0 42.1% -> 31.2% (76b -> 493b): CTaskSimpleJump got its layout in c197c65 and the function now compiles to a
  different extent (76b vs 493b), so the percents are not comparable.
declcheck: 5 dangerous = 3 PARAMS + 2 DATA, all agree with the original:
- AddExplosion 0x769940 args 4-6 (callee float, LayoutBulkCall_769940 int): the original reads them as raw dwords:
  7699af mov ecx,[ebp+0x14]; 7699b5 mov eax,[ebp+0x10]; 7699b8 mov edx,[ebp+0x18]; 7699c1 mov [esi+4],ecx.
  The caller (unit_458e20.cpp:2176) passes (int)pdVar4[0..2], pdVar4 an unsigned int*: int->int, bits preserved.
- DATA 0x8a1e10 (0x3e99999a = 0.3f) and 0x8a1e20 (0x3f000000 = 0.5f), declared unsigned int in unit_6a51e0.cpp:
  uses are dword copies into locals, or *(float*)&g_8a1e10 for arithmetic; the one call that takes g_8a1e10 is the
  variadic abort stub Func_41aa80(...), and the real 0x41aa80 does fld DWORD PTR [ebp+8] (the raw dword).

## Task B (integer fields that hold pointers), 2026-12-04
fieldify --retyped: 82 fields / 522 sites -> 0 pointer fields declared int, except the notes below.
Commits a00194c (40 scalar fields, tools/retype_fields.py), 0fca3ba (pad/array pointer slots), and the CPed arrays below.
- CVehicle::m_hornTimer is NOT a pointer (decremented: a counter); the tool now skips any field with ++/--/compound use.
- CPed::field_460 is a one-byte char; the EventHandler.cpp reads were CVehicle::m_driver through `other` (a vehicle).
- CPed::field_488 -> void* field_488[19] (19 bone-frame pointers), CPed::field_4f4 -> field_4f4/4f8/4fc/500 (pointers),
  field_504/508 (shorts): sizes unchanged on 32-bit.
- Ped.cpp: `for (k < 6) ((int*)&field_4f4)[k] = 0;` clears the six dwords: a 32-bit layout assumption (on 64-bit the pointer
  fields are 8 bytes). Left in loop form because the byte-identical codegen needs it.
- CUnk_68a8e0::data[12] (1 site): the value is only forwarded as a call argument; nothing proves it is a pointer, left.
- Still on 64-bit as ints (compile on 32-bit; the union fields sit at 8-byte offsets on 64-bit): pad_48c[0]/[4] reads in World.cpp,
  CarEnterExit.cpp, Trailer.cpp; Boat.cpp pad_580[12]; pad_4e4 ints in unit_427520/44a000/466292; pad_81c ints in unit_5d7270;
  remaining *(int*)&pad[K] sites on pointer pads in Automobile.cpp/Vehicle.cpp (pad_580[0], pad_4e4[40]).
- Task A leftovers: see the Task A section (two drafts rewritten by others, five declcheck results proven against the asm).

## Task C (beyond-size), 2026-12-04
fieldify.py --apply summary: beyond-size 1321 -> 52. Commits 8276a92 (188 placeholder classes get the fields their methods access, 1031 sites),
695c769, 22c5268 (incomplete types: includes, CListNode_4b0300 {prev,next}, RwCamera_fx prefix from the RW SDK), 18315d3 (24 placeholders defined in
several files), 1c0d3c7e (subclass casts / missing slots on two kinds of evidence). tools/synth_fields.py is the placeholder tool.
Left (52 sites), with the reason:
- CTaskComplexFollowNodeRoute::Func_69db60 (23): no caller, no vtable reference, not in classes.tsv; it reads +0x60..0x6d past the 0x60 `new` size: an unidentified
  subclass; dead code. Left raw.
- CListNode_4b0300 (6): reads at +8/+0xa/+0x1c belong to the entry type that embeds the link header; the entry type of the +0x5c list in unit_5a6240 is unproven.
- CVehicle (5), CTask (5), CEntity (1), CTaskSimpleHoldEntity (1): the subclass is not provable (TheScripts +0x9b0/+0x718/+0x868/+0x794: no guard,
  +0x9b0 is past CAutomobile; unit_560fe0 660/747: the task is one of 3 or 5 unrelated classes; SetPedPosition reads +0x3c before its type guard, the field
  exists in two subclasses; unit_6c30d0 +0x50: a deliberate overrun ("sic") of a 0x34-byte task).
- CTaskSimpleBeHitWhileMoving (4, +0x744): the original writes [edi+0x744] which is the PED argument (CPed::field_744), the draft writes through `this`.
  Naming it right (ped->field_744) lowers 0x63fb90 25.3 -> 25.1, so the original quirk stays until that function is reworked.
- CTaskComplexSeekEntityAnyMeans<...XYOffset_68a> (3): CTaskComplexSeekEntityXY_68a (push 0x58, ctor 0x68a6c0) exists only in unit_688710.cpp: it needs a shared header first.
- CV3_745 (2), FxInfo_c (1, FxInfo.h redeclares CFxInfoList), CModelInfoSlot_4cea20 (1): not examined further.
- Reverted: 0x622610 and 0x6f6de0 (the synthesised layout lowers them: in tools/fieldify-skip.txt), unit_73eab0 RwFrame::modelling[] (0x744c00 62.9 -> 20.4).
- 64-bit: the synthesised placeholder layouts (188 + 24 classes) are laid out for 32-bit offsets with pad arrays: they are correct named access on 32-bit; on a
  64-bit build their pointer slots shift like every other class (size checks are not claimed for them).

## Task D (char*/int variables with no class), 2026-12-04
Summary line before: base-charptr-var 9,223, base-int-var 3,333 (Task D start). After: 8,871 and 3,269 (15,324 sites in all).
Commits 685d49b9, a9ab219b, 3962799e, 606bf4e6, 79ee348c. Tools: tools/type_vars.py (`--plan/--apply [--levers] [--decide FILE]`: types a char*/int local that
holds a class pointer as `CFoo* v = (CFoo*)(init)` and wraps every other use back to `((char*)v)`/`((int)(intptr_t)v)`, adds the class header before the first use,
compiles, compares ./match per file and restores what breaks), suggest.py origin = `call Method@receiver`.
Typed: 97 locals with a single-class verdict, 24+5+6 from the lever origins (FindPlayerPed -> CPed, FindPlayerVehicle_560da0 -> CVehicle, GetColModel -> CColModel,
GetPad -> CPad), 6 by hand (CVehicle x4, CPed x2). 150 + 34 + 11 + about 90 reads named. Side effect: typing a variable exposes accesses past the class
(beyond-size 52 -> 76) and non-class bases (base-not-class 1,293 -> 1,446): they are new Task C / E work, not regressions.
Why so little moved: the remaining 12,100 sites are variables with NO class evidence in the code. 2,475 of the 2,758 evidence rows had verdict `none`. What they are:
- file/stream buffers and scratch memory (kept as offsets, as instructed): AEMP3BankLoader, unit_5b3832, unit_5f1820, unit_5d7270 tables;
- RenderWare engine data: gRwEngineInstance*, gRwEngine_54e, gD_d23664, RwCamera locals from 0xbfcd9c (no RW class headers here);
- untyped table/array entries: gModelInfos (model infos of unknown subclass), gWeaponInfos, gMenus_c36470, gBlips_c36858, gPieces_cd2178, gHandling_caca24, gCamTab;
- parameters (561 of them, 2,262 sites): typing one changes a signature; a top-of-function typed local (`CFoo* v = (CFoo*)v_`) is possible only where one class is proven;
- placeholder classes that mix unrelated structs (CUnk_625f30, CUnk_516ff4, CUnk_4d8050), generic vehicle/entity functions where the subclass depends on a branch, locals reassigned
  or address-taken (type_vars skips them: 47 reassigned, 5 compound, 1 address taken).
- 22 locals were restored by type_vars: compile errors or a lower ./match.
Idea if someone continues: a param-local mode in type_vars (rename param to `v_`, add the typed local) for the ~15 params with one proven class (CarCtrl 1566/1667 CVehicle, unit_5483f0:4543 CPed).


## Correction to the Task D notes (2026-12-04, after review)
The Task D section lists the file buffers, RenderWare engine data and untyped global tables as "stays raw". That is wrong for the roots: globals such as gKeyCur_c00530,
gModelInfos, gWeaponInfos, gMenus_c36470, gBlips_c36858, gPieces_cd2178, gHandling_caca24, gCamTab and the RW engine instance are the ROOTS of many raw reads
(base-not-class 1,446 + base-other 958 sites, and the base-charptr-var sites that trace to them). They are Task D2 (type the roots, then retype what hangs off them), not residue.
Only true stream/file scratch buffers stay as offsets.

## Task E (small categories), 2026-12-04
whole-object 378 -> 0 (commit 88652b04): the raw-view unions already existed (CEntity::m_flags +0x1c, m_typeStatus +0x36, CPhysical::m_physicalFlags +0x40,
CVehicle::m_pHandlingData +0x384 pointer union). fieldify resolve() stopped at the anonymous union itself (path empty = "whole-object"); it now descends. No header changed.
macro-nested 189 -> 0: 121 + 57 were two macro families in unit_516ff4.cpp (AC_536/OC_536 via CCamera::field_59, TGT_536 via CCamera::field_958); 63 elsewhere:
CAutomobile::m_aCarNodes[] (RENDER_FIRST_6d0), CVehicle m_vecMoveSpeed / m_gasPedal / m_driver, CNode_71e570::field_8, PLANE -> CAEGlobalWeaponAudioEntity::m_Physical,
CAEPedAudioEntity::m_windVolume (+0x158, new), CAEPedSpeechAudioEntity::m_speechSlot (+0xa8, new), the menu PG macro (pad forms: that class still keeps pad_53/pad_158 arrays).
base-not-class and base-other: left for Task D2 (type the roots).
