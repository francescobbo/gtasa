// CCredits: the end credits (0x5c0660-0x5c9b15). Names follow the Android build's class of the same name.
// Boundary: unproven: the three functions float between objmap blocks.
#include "Credits.h"
#include "Camera.h"
#include "Font.h"
#include "RwHelpers.h"
#include "Screen.h"
#include "Text.h"
#include "Timer.h"

// names ours (the Android build has the same three, also unconfirmed)
#define CREDITS_MS_PER_PIXEL 23.0f   // the credits scroll up a pixel every this many ms
#define CREDITS_LINE_HEIGHT 20.0     // a line's height and a blank space's, at scale 1
#define CREDITS_SPACE_HEIGHT 25.0
#define CREDITS_SCALE 1.1f
#define CREDITS_SMALL_SCALE 0.78f

#define SPACE1 PrintCreditSpace(0.5f, PixelsDown)
#define SPACE2 PrintCreditSpace(1.0f, PixelsDown)
#define SPACE3 PrintCreditSpace(1.5f, PixelsDown)

// one credit line: a header (white) or a name (grey); both use the locals of RenderCredits
#define HEADER(key) PrintCreditText(CREDITS_SCALE, CREDITS_SCALE, gText.Get(key), PixelsDown, PixelsScrolled, true)
#define NAME(key) PrintCreditText(CREDITS_SCALE, CREDITS_SCALE, gText.Get(key), PixelsDown, PixelsScrolled, false)
// the smaller lines of the middle sections
#define SMALL_HEADER(key) PrintCreditText(CREDITS_SMALL_SCALE, CREDITS_SMALL_SCALE, gText.Get(key), PixelsDown, PixelsScrolled, true)
#define SMALL_NAME(key) PrintCreditText(CREDITS_SMALL_SCALE, CREDITS_SMALL_SCALE, gText.Get(key), PixelsDown, PixelsScrolled, false)

// 0x5c0660
void CCredits::PrintCreditText(float ScaleX, float ScaleY, const char* pString, unsigned& PixelsDown, float PixelsScrolled, bool bHeader) {
    float ScreenHeight = gScreenH;
    float OnScreenY = ScreenHeight + CREDITS_LINE_HEIGHT + (float)PixelsDown - PixelsScrolled;
    if (OnScreenY > 20.0f && OnScreenY < ScreenHeight - CREDITS_LINE_HEIGHT) {
        FontSetScale(ScaleX, ScaleY);
        FontSetColor(CRGBA(0, 0, 0, 0xff));
        PrintString(gScreenW / 2, OnScreenY, pString);
        if (bHeader)
            FontSetColor(CRGBA(0xff, 0xff, 0xff, 0xff));
        else
            FontSetColor(CRGBA(0xd2, 0xd2, 0xd2, 0xd2));
        PrintString(gScreenW / 2 - 1, OnScreenY - 1.0, pString);
    }
    PixelsDown += ScaleY * CREDITS_LINE_HEIGHT;
}

// 0x5c07f0
void CCredits::PrintCreditSpace(float ScaleY, unsigned& PixelsDown) {
    PixelsDown += ScaleY * CREDITS_SPACE_HEIGHT;
}

// 0x5c0870
void CCredits::RenderCredits() {
    SetDefaultRenderStates();
    
    unsigned PixelsDown = 0;
    float PixelsScrolled = (gTimeMs - CreditsStartTime) / CREDITS_MS_PER_PIXEL;
    
    FontSetBackground(false, false);
    FontSetCentreSize(gScreenW * 0.92f);
    FontSetOrientation(FO_CENTRE);
    FontSetProportional(true);
    FontSetFontStyle(FO_FONT_STYLE_STANDARD);
    FontSetEdge(0);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    
    HEADER("CRED000");
    
    SPACE3;
    HEADER("CRED001");
    NAME("CRED002");
    
    SPACE3;
    HEADER("CRED003");
    NAME("CRED004");
    
    SPACE3;
    HEADER("CRED005");
    NAME("CRED006");
    NAME("CRED007");
    
    SPACE3;
    HEADER("CRED008");
    NAME("CRED009");
    
    SPACE3;
    HEADER("CRD009A");
    NAME("CRD009B");
    NAME("CRD009C");
    NAME("CRD009D");
    
    SPACE3;
    HEADER("CRED019");
    NAME("CRED020");
    
    SPACE3;
    HEADER("CRED010");
    NAME("CRED011");
    
    SPACE3;
    HEADER("CRED012");
    NAME("CRED013");
    NAME("CRED014");
    NAME("CRD014A");
    NAME("CRED015");
    
    SPACE3;
    HEADER("CRED016");
    NAME("CRD016A");
    NAME("CRED017");
    NAME("CRED018");
    
    SPACE3;
    HEADER("CRED028");
    NAME("CRED029");
    
    SPACE3;
    HEADER("CRED030");
    NAME("CRED031");
    
    SPACE3;
    HEADER("CRED032");
    NAME("CRED033");
    NAME("CRED034");
    NAME("CRED035");
    NAME("CRED036");
    
    SPACE3;
    HEADER("CRED047");
    NAME("CRED048");
    
    SPACE3;
    HEADER("CRED049");
    NAME("CRED050");
    NAME("CRED051");
    NAME("CRED052");
    
    SPACE3;
    HEADER("CRED053");
    NAME("CRED054");
    
    SPACE3;
    HEADER("CRED055");
    NAME("CRED056");
    NAME("CRED057");
    
    SPACE3;
    HEADER("CRED058");
    NAME("CRED059");
    
    SPACE3;
    HEADER("CRED060");
    NAME("CRED061");
    NAME("CRED062");
    NAME("CRED063");
    
    SPACE3;
    HEADER("CRED021");
    NAME("CRED022");
    
    SPACE3;
    HEADER("CRED023");
    NAME("CRED024");
    NAME("CRED025");
    NAME("CRED026");
    NAME("CRED027");
    
    SPACE3;
    HEADER("CRED064");
    NAME("CRED065");
    
    SPACE3;
    HEADER("CRED066");
    NAME("CRED067");
    NAME("CRED068");
    
    SPACE3;
    HEADER("CRED069");
    NAME("CRED070");
    
    SPACE3;
    HEADER("CRED071");
    NAME("CRED072");
    NAME("CRED073");
    NAME("CRED074");
    NAME("CRED075");
    
    SPACE3;
    HEADER("CRED037");
    NAME("CRED038");
    
    SPACE3;
    HEADER("CRED039");
    NAME("CRED040");
    
    SPACE3;
    HEADER("CRED041");
    NAME("CRED042");
    NAME("CRED043");
    
    SPACE3;
    HEADER("CRED044");
    NAME("CRED991");
    NAME("CRED045");
    NAME("CRED046");
    
    SPACE3;
    HEADER("CRED076");
    NAME("CRED077");
    NAME("CRED078");
    NAME("CRED079");
    NAME("CRED080");
    NAME("CRED081");
    NAME("CRED100");
    NAME("CRED082");
    NAME("CRED083");
    NAME("CRED084");
    NAME("CRED085");
    NAME("CRED086");
    NAME("CRED087");
    
    SPACE3;
    HEADER("CRED088");
    NAME("CRED089");
    NAME("CRED090");
    NAME("CRED091");
    NAME("CRED092");
    NAME("CRED093");
    NAME("CRED094");
    NAME("CRED095");
    NAME("CRED096");
    NAME("CRED097");
    NAME("CRED098");
    NAME("CRED099");
    NAME("CRED101");
    NAME("CRED102");
    
    SPACE3;
    HEADER("CRED103");
    NAME("CRED104");
    
    SPACE3;
    HEADER("CRED105");
    NAME("CRED106");
    
    SPACE3;
    HEADER("CRED107");
    NAME("CRED108");
    
    SPACE3;
    HEADER("CRED109");
    NAME("CRED110");
    
    SPACE3;
    HEADER("CRED111");
    SPACE2;
    NAME("CRED112");
    
    SPACE3;
    HEADER("CRED113");
    NAME("CRED114");
    NAME("CRED115");
    
    SPACE3;
    HEADER("CRED116");
    NAME("CRED117");
    
    SPACE3;
    HEADER("CRED118");
    NAME("CRED997");
    NAME("CRD118A");
    NAME("CRED119");
    NAME("CRED120");
    NAME("CRED996");
    NAME("CRD120A");
    NAME("CRED121");
    NAME("CRD121A");
    NAME("CRED995");
    NAME("CRED122");
    NAME("CRED994");
    NAME("CRED123");
    NAME("CRED124");
    NAME("CRED125");
    NAME("CRED126");
    NAME("CRD126A");
    NAME("CRD126B");
    NAME("CRED127");
    NAME("CRED128");
    NAME("CRED129");
    NAME("CRD129A");
    NAME("CRED130");
    NAME("CRED131");
    NAME("CRED132");
    NAME("CRED133");
    NAME("CRED134");
    NAME("CRED992");
    NAME("CRD134A");
    NAME("CRED135");
    NAME("CRED136");
    NAME("CRD136A");
    NAME("CRED137");
    NAME("CRED138");
    NAME("CRD138A");
    NAME("CRED139");
    NAME("CRED140");
    NAME("CRED141");
    NAME("CRED993");
    NAME("CRED142");
    NAME("CRED143");
    NAME("CRED717");
    NAME("CRED718");
    
    SPACE3;
    HEADER("CRED144");
    NAME("CRED145");
    
    SPACE3;
    HEADER("CRED146");
    NAME("CRED147");
    
    SPACE3;
    HEADER("CRED148");
    NAME("CRED149");
    
    SPACE3;
    HEADER("CRED150");
    NAME("CRED151");
    
    SPACE3;
    HEADER("CRED152");
    NAME("CRED153");
    NAME("CRD153A");
    NAME("CRED154");
    NAME("CRD154A");
    
    SPACE3;
    HEADER("CRED155");
    NAME("CRED156");
    
    SPACE3;
    HEADER("CRED157");
    NAME("CRED158");
    NAME("CRED159");
    
    SPACE3;
    
    SPACE3;
    HEADER("CRED199");
    
    SPACE3;
    HEADER("CRED200");
    NAME("CRED201");
    
    SPACE3;
    HEADER("CRED202");
    NAME("CRED203");
    
    SPACE3;
    HEADER("CRED204");
    NAME("CRED205");
    
    SPACE3;
    HEADER("CRED206");
    NAME("CRED207");
    
    SPACE3;
    HEADER("CRED208");
    NAME("CRED209");
    
    SPACE3;
    HEADER("CRED210");
    NAME("CRED211");
    
    SPACE3;
    HEADER("CRED212");
    NAME("CRED213");
    
    SPACE3;
    HEADER("CRED214");
    NAME("CRED215");
    NAME("CRED216");
    NAME("CRED217");
    
    SPACE3;
    HEADER("CRED218");
    NAME("CRED219");
    NAME("CRED220");
    NAME("CRED221");
    NAME("CRED222");
    NAME("CRED223");
    NAME("CRED224");
    NAME("CRED225");
    NAME("CRED226");
    NAME("CRED227");
    NAME("CRED228");
    NAME("CRED229");
    NAME("CRED230");
    NAME("CRED231");
    NAME("CRED232");
    NAME("CRED233");
    NAME("CRED234");
    
    SPACE3;
    HEADER("CRED235");
    NAME("CRED236");
    
    SPACE3;
    HEADER("CRED237");
    NAME("CRED238");
    NAME("CRED239");
    
    SPACE3;
    HEADER("CRED240");
    NAME("CRED241");
    NAME("CRED242");
    NAME("CRED243");
    NAME("CRED244");
    NAME("CRED245");
    
    SPACE3;
    HEADER("CRED246");
    NAME("CRED247");
    
    SPACE3;
    HEADER("CRED248");
    NAME("CRED249");
    NAME("CRED250");
    
    SPACE3;
    HEADER("CRED251");
    NAME("CRED252");
    NAME("CRED253");
    
    SPACE3;
    HEADER("CRED254");
    NAME("CRED255");
    NAME("CRED256");
    
    SPACE3;
    HEADER("CRED257");
    NAME("CRED258");
    
    SPACE3;
    HEADER("CRED259");
    NAME("CRED260");
    
    SPACE3;
    HEADER("CRED261");
    SPACE2;
    NAME("CRED262");
    
    SPACE3;
    HEADER("CRED263");
    NAME("CRED264");
    
    SPACE3;
    HEADER("CRED265");
    NAME("CRED266");
    NAME("CRED267");
    
    SPACE3;
    HEADER("CRED999");
    SPACE2;
    NAME("CRED998");
    
    SPACE3;
    HEADER("CRED268");
    NAME("CRED269");
    NAME("CRED270");
    NAME("CRED271");
    NAME("CRED272");
    NAME("CRED273");
    
    SPACE3;
    HEADER("CRED274");
    NAME("CRED275");
    NAME("CRED276");
    
    SPACE3;
    
    SPACE3;
    HEADER("CRED277");
    
    SPACE3;
    HEADER("CRED278");
    SMALL_NAME("CRED279");
    SPACE1;
    SMALL_NAME("CRED280");
    SMALL_NAME("CRED281");
    SMALL_NAME("CRED282");
    SMALL_NAME("CRED283");
    SMALL_NAME("CRED284");
    SMALL_NAME("CRED285");
    SMALL_NAME("CRED286");
    SMALL_NAME("CRED287");
    SMALL_NAME("CRED288");
    SMALL_NAME("CRED289");
    SMALL_NAME("CRED290");
    SMALL_NAME("CRED291");
    SMALL_NAME("CRED292");
    SMALL_NAME("CRED293");
    SMALL_NAME("CRED294");
    SMALL_NAME("CRED295");
    SMALL_NAME("CRED296");
    SMALL_NAME("CRED297");
    SMALL_NAME("CRED298");
    SMALL_NAME("CRED299");
    SMALL_NAME("CRED300");
    SMALL_NAME("CRED301");
    SMALL_NAME("CRED302");
    SMALL_NAME("CRED303");
    SMALL_NAME("CRED304");
    SMALL_NAME("CRED305");
    SMALL_NAME("CRED306");
    SMALL_NAME("CRED307");
    SMALL_NAME("CRED308");
    SMALL_NAME("CRD308A");
    SMALL_NAME("CRD308B");
    SMALL_NAME("CRD308C");
    SMALL_NAME("CRD308D");
    SMALL_NAME("CRD308E");
    SMALL_NAME("CRD308F");
    SMALL_NAME("CRD308G");
    SMALL_NAME("CRD308H");
    SMALL_NAME("CRD308I");
    SMALL_NAME("CRD308J");
    SMALL_NAME("CRD308K");
    SMALL_NAME("CRD308L");
    SPACE1;
    SMALL_NAME("CRD308M");
    
    SPACE3;
    SPACE1;
    SMALL_NAME("CRD308N");
    
    SPACE3;
    HEADER("CRED309");
    NAME("CRED310");
    
    SPACE3;
    HEADER("CRED311");
    NAME("CRED312");
    NAME("CRED313");
    
    SPACE3;
    HEADER("CRED314");
    SMALL_NAME("CRED315");
    SMALL_NAME("CRED316");
    SMALL_NAME("CRED317");
    SMALL_NAME("CRED318");
    SMALL_NAME("CRED319");
    SMALL_NAME("CRED320");
    SMALL_NAME("CRED321");
    SMALL_NAME("CRED322");
    SMALL_NAME("CRED323");
    SMALL_NAME("CRED324");
    SMALL_NAME("CRED325");
    SMALL_NAME("CRED326");
    SMALL_NAME("CRED327");
    SMALL_NAME("CRED328");
    SMALL_NAME("CRED329");
    SMALL_NAME("CRED330");
    SMALL_NAME("CRED331");
    SMALL_NAME("CRED332");
    SMALL_NAME("CRED333");
    SMALL_NAME("CRED334");
    SMALL_NAME("CRED335");
    SMALL_NAME("CRED336");
    SMALL_NAME("CRED337");
    SMALL_NAME("CRED338");
    SMALL_NAME("CRED339");
    SMALL_NAME("CRED340");
    SMALL_NAME("CRED341");
    SMALL_NAME("CRED342");
    SMALL_NAME("CRED343");
    SMALL_NAME("CRED344");
    SMALL_NAME("CRED345");
    SMALL_NAME("CRED346");
    SMALL_NAME("CRED347");
    SMALL_NAME("CRED348");
    SMALL_NAME("CRED349");
    SMALL_NAME("CRED350");
    SMALL_NAME("CRED351");
    SMALL_NAME("CRED352");
    SMALL_NAME("CRED353");
    SMALL_NAME("CRED354");
    SMALL_NAME("CRED355");
    SMALL_NAME("CRED356");
    SMALL_NAME("CRED357");
    SMALL_NAME("CRED358");
    SMALL_NAME("CRED359");
    SMALL_NAME("CRED360");
    SMALL_NAME("CRED361");
    SMALL_NAME("CRED362");
    SMALL_NAME("CRED363");
    SMALL_NAME("CRED364");
    SMALL_NAME("CRED365");
    SMALL_NAME("CRED366");
    SMALL_NAME("CRED367");
    SMALL_NAME("CRED368");
    SMALL_NAME("CRED369");
    SMALL_NAME("CRED370");
    SMALL_NAME("CRED371");
    SMALL_NAME("CRED372");
    SMALL_NAME("CRED373");
    SMALL_NAME("CRED374");
    SMALL_NAME("CRED375");
    SMALL_NAME("CRED376");
    SMALL_NAME("CRED377");
    SMALL_NAME("CRED378");
    SMALL_NAME("CRED379");
    SMALL_NAME("CRED380");
    SMALL_NAME("CRED381");
    SMALL_NAME("CRED382");
    SMALL_NAME("CRED383");
    SMALL_NAME("CRED384");
    SMALL_NAME("CRED385");
    SMALL_NAME("CRED386");
    SMALL_NAME("CRED387");
    SMALL_NAME("CRED388");
    SMALL_NAME("CRED389");
    SMALL_NAME("CRED390");
    SMALL_NAME("CRED391");
    SMALL_NAME("CRED392");
    SMALL_NAME("CRED393");
    SMALL_NAME("CRED394");
    SMALL_NAME("CRED395");
    SMALL_NAME("CRED396");
    SMALL_NAME("CRED397");
    
    SPACE3;
    HEADER("CRED398");
    NAME("CRED399");
    
    SPACE3;
    HEADER("CRED400");
    NAME("CRED401");
    NAME("CRED402");
    
    SPACE3;
    HEADER("CRED403");
    NAME("CRED404");
    NAME("CRED405");
    NAME("CRED406");
    NAME("CRED407");
    NAME("CRED408");
    NAME("CRED409");
    SPACE1;
    HEADER("CRED410");
    NAME("CRED411");
    NAME("CRED412");
    NAME("CRED413");
    NAME("CRED414");
    NAME("CRED415");
    NAME("CRED416");
    
    SPACE3;
    HEADER("CRED417");
    SMALL_NAME("CRED418");
    SMALL_NAME("CRED419");
    SMALL_NAME("CRED420");
    SMALL_NAME("CRED421");
    SMALL_NAME("CRED422");
    SMALL_NAME("CRED423");
    SMALL_NAME("CRED424");
    SMALL_NAME("CRED425");
    SMALL_NAME("CRED426");
    SMALL_NAME("CRED427");
    SMALL_NAME("CRED428");
    SMALL_NAME("CRED429");
    SMALL_NAME("CRED430");
    SMALL_NAME("CRED431");
    SMALL_NAME("CRED432");
    SMALL_NAME("CRED433");
    SMALL_NAME("CRED434");
    SMALL_NAME("CRED435");
    SMALL_NAME("CRED436");
    SMALL_NAME("CRED437");
    SMALL_NAME("CRED438");
    SMALL_NAME("CRED439");
    SMALL_NAME("CRED440");
    SMALL_NAME("CRED441");
    SMALL_NAME("CRED442");
    SMALL_NAME("CRED443");
    SMALL_NAME("CRED444");
    SMALL_NAME("CRED445");
    SMALL_NAME("CRED446");
    SMALL_NAME("CRED447");
    SMALL_NAME("CRED448");
    SMALL_NAME("CRED449");
    
    SPACE3;
    HEADER("CRED450");
    NAME("CRED451");
    
    SPACE3;
    HEADER("CRED452");
    NAME("CRED453");
    
    SPACE3;
    HEADER("CRED454");
    NAME("CRED455");
    
    SPACE3;
    HEADER("CRD455A");
    NAME("CRD455B");
    
    SPACE3;
    HEADER("CRD455C");
    NAME("CRD455D");
    
    SPACE3;
    HEADER("CRED456");
    SMALL_NAME("CRED457");
    SMALL_NAME("CRED458");
    SMALL_NAME("CRED459");
    SMALL_NAME("CRED460");
    SMALL_NAME("CRED461");
    SMALL_NAME("CRED462");
    SMALL_NAME("CRED463");
    SMALL_NAME("CRED464");
    SMALL_NAME("CRED465");
    SMALL_NAME("CRED466");
    SMALL_NAME("CRED467");
    SMALL_NAME("CRED468");
    SMALL_NAME("CRED469");
    SMALL_NAME("CRED470");
    SMALL_NAME("CRED471");
    SMALL_NAME("CRED472");
    SMALL_NAME("CRED473");
    SMALL_NAME("CRED474");
    SMALL_NAME("CRED475");
    SMALL_NAME("CRED476");
    SMALL_NAME("CRED477");
    SMALL_NAME("CRED478");
    SMALL_NAME("CRED479");
    SMALL_NAME("CRED480");
    SMALL_NAME("CRED481");
    SMALL_NAME("CRED482");
    SMALL_NAME("CRED483");
    SMALL_NAME("CRED484");
    SMALL_NAME("CRED485");
    SMALL_NAME("CRED486");
    SMALL_NAME("CRED487");
    SMALL_NAME("CRED488");
    SMALL_NAME("CRED489");
    SMALL_NAME("CRED490");
    SMALL_NAME("CRED491");
    SMALL_NAME("CRED492");
    SMALL_NAME("CRED493");
    SMALL_NAME("CRED494");
    SMALL_NAME("CRED495");
    SMALL_NAME("CRED496");
    SMALL_NAME("CRED497");
    SMALL_NAME("CRED498");
    
    SPACE3;
    HEADER("CRED499");
    NAME("CRED500");
    NAME("CRED501");
    
    SPACE3;
    HEADER("CRED502");
    NAME("CRED503");
    NAME("CRED504");
    
    SPACE3;
    HEADER("CRED505");
    NAME("CRED506");
    NAME("CRED507");
    NAME("CRED508");
    NAME("CRED509");
    NAME("CRED510");
    NAME("CRED511");
    NAME("CRED512");
    NAME("CRED515");
    NAME("CRED516");
    NAME("CRED517");
    NAME("CRED518");
    NAME("CRED519");
    NAME("CRED520");
    NAME("CRED521");
    NAME("CRED522");
    NAME("CRED523");
    NAME("CRED524");
    NAME("CRED525");
    NAME("CRED526");
    NAME("CRED527");
    NAME("CRED529");
    NAME("CRED530");
    NAME("CRED531");
    NAME("CRED532");
    NAME("CRED533");
    NAME("CRED534");
    NAME("CRED535");
    NAME("CRED536");
    NAME("CRED537");
    NAME("CRED538");
    NAME("CRED539");
    NAME("CRED540");
    NAME("CRED541");
    NAME("CRD541A");
    NAME("CRD541B");
    NAME("CRD541C");
    
    SPACE3;
    HEADER("CRED542");
    NAME("CRED543");
    NAME("CRED544");
    NAME("CRED545");
    
    SPACE3;
    
    SPACE3;
    HEADER("CRED600");
    
    SPACE3;
    HEADER("CRED601");
    NAME("CRED602");
    
    SPACE3;
    HEADER("CRED603");
    NAME("CRED604");
    
    SPACE3;
    HEADER("CRED605");
    NAME("CRED606");
    NAME("CRED607");
    NAME("CRED608");
    
    SPACE3;
    HEADER("CRED609");
    NAME("CRED610");
    NAME("CRED611");
    NAME("CRED612");
    NAME("CRED613");
    NAME("CRED614");
    NAME("CRED615");
    NAME("CRED616");
    NAME("CRED617");
    NAME("CRED618");
    NAME("CRED619");
    
    SPACE3;
    HEADER("CRED620");
    NAME("CRED621");
    NAME("CRED622");
    NAME("CRED623");
    NAME("CRED624");
    NAME("CRED625");
    NAME("CRED626");
    NAME("CRED627");
    NAME("CRED628");
    
    SPACE3;
    HEADER("CRED629");
    NAME("CRED630");
    
    SPACE3;
    HEADER("CRED700");
    NAME("CRED701");
    NAME("CRED702");
    NAME("CRED703");
    NAME("CRED704");
    NAME("CRED705");
    NAME("CRED706");
    NAME("CRED707");
    NAME("CRED708");
    NAME("CRED709");
    NAME("CRED710");
    NAME("CRED711");
    NAME("CRED712");
    NAME("CRED713");
    NAME("CRED714");
    NAME("CRED715");
    NAME("CRED716");

    FontRender();
    
    if (gCamera.m_WideScreenOn != '\0') {
        gCamera.DrawBorders();
    }
    
    if ((gScreenH + PixelsDown) - PixelsScrolled < -10.0f) {
        bCreditsGoing = 0;
    }
}
