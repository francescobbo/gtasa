#pragma once

// declared for the units that call them (tools/declhome.py --move)
void FinishRunAnimCB(CAnimBlendAssociation* assoc, void* data); // 0x639f60
void RunNamedAnimFinishCB(CAnimBlendAssociation* assoc, void* data);                                    // 0x63a180 finish callback (moves the ped, see 0x63a1f0)
