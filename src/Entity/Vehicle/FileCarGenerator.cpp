#include <string.h>
#include "Maths.h"
#include "NodeNamePlugin.h"
#include "Pool.h"
#include "Vector.h"
#include "Box.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColBox.h"
#include "ColTriangle.h"
#include "ColSphere.h"
#include "CompressedVector.h"
#include "tColFileHeader234.h"
#include "tColFileSphere.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "CDamageAtomicModelInfo.h"
#include "CarGenerator.h"
#include "FileCarGenerator.h"
#include <stdio.h>
#include "DataGlobalsC.h"
#include "CShortPosRecord.h"
#include "CBoxHolder.h"
#include "rw_api.h"
#include "RpAtomic.h"

// Boundary: AddCarGenerator (0x547920): CFileCarGenerator's loader, the only function of its run.
// 0x547920
void AddCarGenerator_547920(CFileCarGenerator* c, int ipl) {
    int i = AddCarGenerator(c->x, c->y, c->z, c->angle * 180.0f / PI, c->model, (short)c->c1,
                            (short)c->c2, c->flags & 1, (unsigned char)c->alarm, (unsigned char)c->lock,
                            (unsigned short)c->minDelay, (unsigned short)c->maxDelay, (unsigned char)ipl,
                            c->flags & 2);
    if (i >= 0)
        gCarGenerators[(unsigned short)i].SwitchOn();
}
