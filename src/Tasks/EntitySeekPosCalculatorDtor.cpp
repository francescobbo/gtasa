// Boundary: unproven: a fragment between the patrol-route and the CTaskSimpleGoTo units; named by content.
// Unit 0x691013–0x691060: an out-of-line copy of the CEntitySeekPosCalculator dtor (inline in the header).
#include "EntitySeekPosCalculator.h"

// 0x691020 target: ??1CEntitySeekPosCalculator@@QAE@XZ

// emits the out-of-line copy of ~CEntitySeekPosCalculator for 0x691020
// (no inlining here keeps that copy emitted)
#pragma inline_depth(0)
void CEntitySeekPosCalculator_dtor_emit_691020(CEntitySeekPosCalculator* p) { p->~CEntitySeekPosCalculator(); }
#pragma inline_depth()
