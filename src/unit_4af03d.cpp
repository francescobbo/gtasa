// units.txt row 0x4af03d-0x4af910: the FxInfo_c factory.
#include "FxInfo.h"

// 0x4af040
FxInfo_c* CFxInfoList::CreateInfo(int type) {
    switch (type) {
        case 0x1001:
            return new FxInfoEmRate_c;
        case 0x1004:
            return new FxInfoEmSize_c;
        case 0x1008:
            return new FxInfoEmSpeed_c;
        case 0x1010:
            return new FxInfoEmDir_c;
        case 0x1020:
            return new FxInfoEmAngle_c;
        case 0x1040:
            return new FxInfoEmLife_c;
        case 0x1080:
            return new FxInfoEmPos_c;
        case 0x1100:
            return new FxInfoEmWeather_c;
        case 0x1200:
            return new FxInfoEmRotation_c;
        case 0x2001:
            return new FxInfoNoise_c;
        case 0x2002:
            return new FxInfoForce_c;
        case 0x2004:
            return new FxInfoFriction_c;
        case 0x2008:
            return new FxInfoAttractPt_c;
        case 0x2010:
            return new FxInfoAttractLine_c;
        case 0x2020:
            return new FxInfoGroundCollide_c;
        case 0x2040:
            return new FxInfoWind_c;
        case 0x2080:
            return new FxInfoJitter_c;
        case 0x2100:
            return new FxInfoRotSpeed_c;
        case 0x2200:
            return new FxInfoFloat_c;
        case 0x2400:
            return new FxInfoUnderwater_c;
        case 0x4001:
            return new FxInfoColour_c;
        case 0x4002:
            return new FxInfoSize_c;
        case 0x4004:
            return new FxInfoSpriteRect_c;
        case 0x4008:
            return new FxInfoHeatHaze_c;
        case 0x4010:
            return new FxInfoTrail_c;
        case 0x4020:
            return new FxInfoFlat_c;
        case 0x4040:
            return new FxInfoDir_c;
        case 0x4080:
            return new FxInfoAnimTexture_c;
        case 0x4100:
            return new FxInfoColourRange_c;
        case 0x4200:
            return new FxInfoSelfLit_c;
        case 0x4400:
            return new FxInfoColourBright_c;
        case 0x8001:
            return new FxInfoSmoke_c;
    }
    return 0;
}
