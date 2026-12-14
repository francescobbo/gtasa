// Boundary: unproven: objmap low; CText (include/Text.h) with its GXT helpers, key and text tables, and the message
// printing (0x6cb669-0x6cdb40); the tail functions (CRecordTable, CHandlingMgr, CDamageManager, CParamBlock at 0x6cdb40-0x6cdfd0) stay in this unit.
#include "DamageMgr.h"
#include "HudMessages.h"
#include "HandlingMgr.h"
#include "MenuMgr.h"
#include "Text.h"
#include "GxtChunk.h"
#include "Vehicle.h"
// 0x6cb669-0x6cdfd0: trivial functions.
#include <stdio.h>
#include <string.h>
#include <new>
#include "Timer.h"
#include "DataGlobalsC.h"
#include "Messages.h"
#include "ControllerConfig.h"
#include "ParamBlock.h"
#include "RecordTable.h"
#include "TextFunctions.h"
#include "AEAudioPlatform.h"
#include "FileIO.h"
#include "Font.h"
#include "Hash.h"
#include "HudDraw.h"
// Ownership inferred from monotone .bss order between surrounding globals.
char gGxtBuf2[552]; // 0xca7a20
char gGxtBuf[552]; // 0xca7c48
tPreviousBrief gPreviousBriefs[0x14]; // 0xca70c0
tMessage gOnscreenTimers[8]; // 0xca7340
tMessage gBigMessages[7][4]; // 0xca74c0
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// ---- Text (GXT) tables at 0x949960 and the clear functions below (from the exe bring-up).

__declspec(noinline) void ClearPrintsAndBriefs(bool keep);                                                 // 0x6cc7a0
char gGxtAnsiBuf[256]; // 0xca7e78
// 0x89c540 target: ??__EgText@@YAXXZ
// 0x89de50 target: ??__FgText@@YAXXZ
CText gText; // 0x949960
char gMissingText[0x19]; // 0xca7a00 returned for unknown keys

// key name
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Text1 = 0.0004f; // 0x9497fc
// 0x89c500 target: ??__EgGameAccelerationConstX10_Text1@@YAXXZ
float gGameAccelerationConstX10_Text1 = gGameAccelerationConst_Text1 * 10.0; // 0xca70b8
float gGameAccelerationConst_Text2 = 0.0004f; // 0x949954
// 0x89c520 target: ??__EgGameAccelerationConstX10_Text2@@YAXXZ
float gGameAccelerationConstX10_Text2 = gGameAccelerationConst_Text2 * 10.0; // 0xca7e70
// ---- bulk: the remaining functions of the row ----
char g_ca7f78[256]; // 0xca7f78
// GetUpperCase's tables for 0x80-0xff (indexed by c - 0x80): German, Italian, Spanish, then French
unsigned char gUpperCase_949848[128] = {128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 173, 173, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255}; // 0x949848
unsigned char gUpperCaseFrench_9498c8[128] = {128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 65, 65, 65, 65, 132, 133, 69, 69, 69, 69, 73, 73, 73, 73, 79, 79, 79, 79, 85, 85, 85, 85, 173, 173, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255}; // 0x9498c8

// 0x6cce50
bool CKeyArray::Load(unsigned size, FILE* f, int* offset, bool skipRead) {
    m_size = size / 8;
#ifdef GTA_PORT
    unsigned char* bytes = new unsigned char[(size / 8) * PORT_KEY_BYTES];
    m_data = (Key*)bytes;
#else
    m_data = new Key[size / 8];
#endif
    unsigned char b;
    int r; // sic: not set when skipRead is true
    for (unsigned i = 0; i < size; i++) {
        if (!skipRead)
            r = FileRead(f, &b, 1);
        if (r != 1)
            return false;
#ifdef GTA_PORT
        bytes[i] = b;
#else
        ((unsigned char*)m_data)[i] = b; // raw: packed TKEY offset and hash bytes
#endif
        (*offset)++;
    }
#ifdef GTA_PORT
    PortWidenKeys(m_data, m_size);
#endif
    return true;
}

// 0x6ccee0
void CKeyArray::Unload() {
    if (m_data) {
        delete[] m_data;
        m_data = 0;
    }
    m_size = 0;
}

// 0x6ccf90
bool CData::Load(unsigned size, FILE* f, int* offset, bool skipRead) {
    m_size = size;
    m_data = new char[size];
    unsigned char b;
    int r; // sic: not set when skipRead is true
    for (unsigned i = 0; i < size; i++) {
        if (!skipRead)
            r = FileRead(f, &b, 1);
        if (r != 1)
            return false;
        m_data[i] = b;
        (*offset)++;
    }
    return true;
}

// 0x6cd000
void CData::Unload() {
    if (m_data) {
        delete[] m_data;
        m_data = 0;
    }
    m_size = 0;
}

// 0x6cd970
CKeyArray::~CKeyArray() { Unload(); }

// 0x6cd9a0
CData::~CData() { Unload(); }

// 0x6cb670
unsigned short GxtStrlen(const char* s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

// copies at most n - 1 chars of src (none when NULL) and terminates
// 0x6cb690
void GxtStrncpy(char* dst, const char* src, unsigned short n) {
    unsigned short i = 0;
    if (!src) {
        for (; i < n - 1; i++)
            dst[i] = 0;
    } else {
        for (; i < n - 1; i++) {
            char ch = src[i];
            if (!ch)
                break;
            dst[i] = ch;
        }
    }
    dst[i] = 0;
}

// first n characters equal (both strings at least n long, or of equal length)?
// 0x6cb700
bool GxtStrncmp(const char* a, const char* b, unsigned short n) {
    unsigned short la = 0, lb = 0;
    const char* p = a;
    while (*p) {
        p++;
        la++;
    }
    p = b;
    while (*p) {
        p++;
        lb++;
    }
    if (la != lb && (la < n || lb < n))
        return false;
    unsigned short i = 0;
    if (*a) {
        do {
            if (i >= n)
                break;
            if (a[i] != b[i])
                return false;
            i++;
        } while (a[i]);
    }
    return true;
}

// With keep set, groups 1 and 4 are left alone.
// 0x6cb810
void ClearPrints(bool keep) {
    for (short g = 0; g < 7; g++) {
        if (keep && (g == 1 || g == 4))
            continue;
        for (unsigned short i = 0; i < 4; i++) {
            gBigMessages[g][i].Text = 0;
            gBigMessages[g][i].StringToInsert = 0;
        }
    }
    for (unsigned short i = 0; i < 8; i++) {
        gOnscreenTimers[i].Text = 0;
        gOnscreenTimers[i].StringToInsert = 0;
    }
}

// 0x6cb870
void ClearScriptTimers() {
    for (unsigned short i = 0; i < 8; i++) {
        gOnscreenTimers[i].Text = 0;
        gOnscreenTimers[i].StringToInsert = 0;
    }
}

// copies s into out, replacing each ~1~ with the next number (n0 first)
// the brief list (0xca70c0, newest first): text with its numbers and string, unless already there
// 0x6cb890
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* str) {
    unsigned short i = 0;
    if (gPreviousBriefs[0].m_pText) {
        do {
            if (i >= 0x14)
                break;
            if (gPreviousBriefs[i].m_nNumber[0] == n1 && gPreviousBriefs[i].m_nNumber[1] == n2 && gPreviousBriefs[i].m_nNumber[2] == n3 && gPreviousBriefs[i].m_nNumber[3] == n4 && gPreviousBriefs[i].m_nNumber[4] == n5 && gPreviousBriefs[i].m_nNumber[5] == n6 && gPreviousBriefs[i].m_pText == text && gPreviousBriefs[i].m_pString == str)
                return;
            i++;
#ifdef GTA_PORT
        // The original reads gPreviousBriefs[20] here, the first timer's text next to the array, which ends the loop
        // the same way. That is a read past the array: clang takes i < 20 from it, drops the `i == 0x14` test below
        // and the shift writes gPreviousBriefs[20], over the first timer message.
        } while (i < 0x14 && gPreviousBriefs[i].m_pText);
#else
        } while (gPreviousBriefs[i].m_pText);
#endif
        if (i) {
            short j = i - 1;
            if (i == 0x14)
                j--;
            for (; j >= 0; j--)
                gPreviousBriefs[j + 1] = gPreviousBriefs[j];
        }
    }
    gPreviousBriefs[0].m_pText = text;
    gPreviousBriefs[0].m_nNumber[1] = n2;
    gPreviousBriefs[0].m_nNumber[2] = n3;
    gPreviousBriefs[0].m_nNumber[3] = n4;
    gPreviousBriefs[0].m_nNumber[0] = n1;
    gPreviousBriefs[0].m_nNumber[4] = n5;
    gPreviousBriefs[0].m_nNumber[5] = n6;
    gPreviousBriefs[0].m_pString = str;
}

// 0x6cb9c0
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out) {
    if (!s) {
        *out = 0;
        return;
    }
    unsigned char k = 0; // unsigned: the original extends it with movzx before the switch (0x6cba7e)
    char num[12], gxt[12];
    sprintf(num, "%d", n0);
    size_t n = strlen(num);
    GxtStrcpy(num, gxt);
    unsigned len = 0;
    while (s[len])
        len++;
    unsigned i = 0;
    int o = 0;
    while (i < len) {
        if (s[i] == '~' && s[i + 1] == '1' && s[i + 2] == '~') {
            i += 3;
            if (n) {
                memcpy(out + o, gxt, n);
                o += n;
            }
            switch (++k) {
                case 1: sprintf(num, "%d", n1); break;
                case 2: sprintf(num, "%d", n2); break;
                case 3: sprintf(num, "%d", n3); break;
                case 4: sprintf(num, "%d", n4); break;
                case 5: sprintf(num, "%d", n5); break;
            }
            n = strlen(num);
            GxtStrcpy(num, gxt);
        } else
            out[o++] = s[i++];
    }
    out[o] = 0;
}

// replaces each ~a~ in s (400 bytes, in place) with str
// 0x6cbb40
void InsertString(char* s, const char* str) {
    if (!s || !str)
        return;
    int a = 0;
    unsigned b = 0;
    while (s[a])
        a++;
    while (str[b])
        b++;
    unsigned short total = (unsigned short)(a + b);
    char tmp[400];
    unsigned short o = 0;
    unsigned short i = 0;
    if (total) {
        do {
            const char* p = s + i;
            if (p[0] == '~' && p[1] == 'a' && p[2] == '~') {
                i += 3;
                unsigned short n = (unsigned short)b;
                if (n) {
                    const char* q = str;
                    do {
                        tmp[o++] = *q++;
                    } while (--n);
                }
            } else {
                tmp[o++] = *p;
                i++;
            }
        } while (o < total);
    }
    tmp[o] = 0;
    unsigned n = 0;
    if (total) {
        n = total;
        memcpy(s, tmp, n);
        if (total > 399)
            return;
    }
    memset(s + n, 0, (400 - n) & 0xffff);
}

// replaces ~k~~<action>~ tokens with the bound key's name (in place, 400 bytes)
// 0x6cbc50
void ExpandKeyTokens(char* s) {
    if (!s)
        return;
    int len = GxtStrlen(s);
    char keyName[400], out[400];
    memset(keyName, 0, 400);
    unsigned short i = 0, o = 0;
    while (i < (unsigned short)len) {
        if (s[i] == '~' && s[i + 1] == 'k' && s[i + 2] == '~') {
            i += 4;
            bool found = false;
            for (unsigned short a = 0; a < 0x3b && !found; a++) {
                const char* name = gControls.field_22d[a]; // the action names (0xbfd70d)
                unsigned short n = 0;
                for (const char* p = name; *p; p++)
                    n++;
                if (n && GxtStrncmp(s + i, name, n) && s[n + i] == '~') {
                    found = true;
                    gControls.Func_53ea30(a, keyName, 400);
                    i += 1 + n;
                    unsigned short m = 0;
                    for (char* p = keyName; *p; p++)
                        m++;
                    for (char* p = keyName; m; m--) {
                        char c = *p;
                        *p = 0;
                        out[o++] = c;
                        p++;
                    }
                }
            }
        } else
            out[o++] = s[i++];
    }
    out[o] = 0;
    unsigned short n = 0;
    for (char* p = out; *p; p++)
        n++;
    if (n) {
        memcpy(s, out, n);
        if (n > 399)
            return;
    }
    memset(s + n, 0, 400 - n);
}

// text with numbers shown now in the first message slot (the text is expanded into a buffer first, as
// in the original, though the result is unused); with brief, also in the brief list
// 0x6cbfa0
void Func_6cbfa0(const char* text, int time, unsigned short style, int n1, int n2, int n3, int n4, int n5, int n6,
                 char brief) {
    char buf[0x320];
    InsertNumbers(text, n1, n2, n3, n4, n5, n6, buf);
    ExpandKeyTokens(buf);
    for (char* p = buf; *p; p++) // sic: strlen(buf), result unused
        ;
    gOnscreenTimers[0].Text = (char*)text;
    gOnscreenTimers[0].Flags = style;
    gOnscreenTimers[0].VisibleTime = time;
    gOnscreenTimers[0].CreatedAtMS = gTimeMs;
    gOnscreenTimers[0].num[0] = n1;
    gOnscreenTimers[0].num[1] = n2;
    gOnscreenTimers[0].num[2] = n3;
    gOnscreenTimers[0].num[3] = n4;
    gOnscreenTimers[0].num[4] = n5;
    gOnscreenTimers[0].num[5] = n6;
    gOnscreenTimers[0].StringToInsert = 0;
    gOnscreenTimers[0].PreviousBrief = brief;
    if (brief)
        AddToBrief(text, n1, n2, n3, n4, n5, n6, 0);
}

// text with numbers as the big message of a style (first of its 4 slots)
// 0x6cc080
void Func_6cc080(const char* text, int time, unsigned short style, int n1, int n2, int n3, int n4, int n5, int n6) {
    char buf[0x320];
    InsertNumbers(text, n1, n2, n3, n4, n5, n6, buf);
    ExpandKeyTokens(buf);
    for (char* p = buf; *p; p++) // sic: strlen(buf), result unused
        ;
    gBigMessages[style][0].Text = (char*)text;
    gBigMessages[style][0].Flags = 0;
    gBigMessages[style][0].VisibleTime = time;
    gBigMessages[style][0].CreatedAtMS = gTimeMs;
    gBigMessages[style][0].num[0] = n1;
    gBigMessages[style][0].num[1] = n2;
    gBigMessages[style][0].num[2] = n3;
    gBigMessages[style][0].num[3] = n4;
    gBigMessages[style][0].num[4] = n5;
    gBigMessages[style][0].num[5] = n6;
    gBigMessages[style][0].StringToInsert = 0;
}

// every queued message (0xca7340) with this text removed, the queue moved up; when it was the first,
// the next one starts now (and goes to the brief list when flagged)
// 0x6cc460
void Func_6cc460(const char* text) {
    bool again;
    do {
        again = false;
        bool found = false;
        unsigned short i = 0;
        while (gOnscreenTimers[i].Text && !found) {
            const char* a = gOnscreenTimers[i].Text;
            const char* b = text;
            while (*a == *b) {
                a++;
                b++;
                if (!*b && !*a) {
                    found = true;
                    again = true;
                    break;
                }
            }
            if (!found)
                i++;
            if (i >= 8)
                break;
        }
        if (!found)
            continue;
        short j;
        if (i == 0) {
            gOnscreenTimers[0].Text = 0;
            for (j = 0; gOnscreenTimers[j + 1].Text;) {
                gOnscreenTimers[j] = gOnscreenTimers[j + 1];
                if (++j >= 7)
                    break;
            }
            gOnscreenTimers[j].Text = 0;
            gOnscreenTimers[0].CreatedAtMS = gTimeMs;
            tMessage& m = gOnscreenTimers[0];
            if (m.Text && m.PreviousBrief)
                AddToBrief(m.Text, m.num[0], m.num[1], m.num[2], m.num[3], m.num[4], m.num[5], m.StringToInsert);
        } else {
            gOnscreenTimers[i].Text = 0;
            j = i;
            if (i < 7) {
                while (gOnscreenTimers[j + 1].Text) {
                    gOnscreenTimers[j] = gOnscreenTimers[j + 1];
                    if (++j >= 7)
                        break;
                }
            }
            gOnscreenTimers[j].Text = 0;
        }
    } while (again);
}

// clears message group g (its first text goes through 0x6cc5e0)
// 0x6cc760
void Func_6cc760(int g) {
    if (gBigMessages[g][0].Text)
        RemoveBigMessage(gBigMessages[g][0].Text);
    gBigMessage[g][0] = 0;
    gBigMessageInUse[g] = 0.0f;
}

// 0x6cc7a0
void ClearPrintsAndBriefs(bool keep) {
    ClearPrints(keep);
    for (unsigned short i = 0; i < 20; i++) {
        gPreviousBriefs[i].m_pText = 0;
        gPreviousBriefs[i].m_pString = 0;
    }
    GetRidOfAllHudMessages(keep);
}

// clears every message slot
// 0x6cc7e0
void InitMessages() {
    for (unsigned short g = 0; g < 7; g++) {
        for (unsigned short i = 0; i < 4; i++) {
            gBigMessages[g][i].Text = 0;
            gBigMessages[g][i].StringToInsert = 0;
        }
    }
    for (unsigned short i = 0; i < 8; i++) {
        gOnscreenTimers[i].Text = 0;
        gOnscreenTimers[i].StringToInsert = 0;
    }
    for (unsigned short i = 0; i < 20; i++) {
        gPreviousBriefs[i].m_pText = 0;
        gPreviousBriefs[i].m_pString = 0;
    }
}

// expands the current big messages (when `all`) and the first queued one into the HUD buffers
// expired messages: each group's queue and the brief queue move up one record
// 0x6cc840
void Func_6cc840() {
    tMessage* all = &gBigMessages[0][0];
    short k = 0;
    for (int g = 0; g < 7; g++) {
        tMessage* head = &all[g * 4];
        if (head->Text && gTimeMs > head->VisibleTime + head->CreatedAtMS) {
            head->Text = 0;
            for (; k < 3; k++) {
                if (!all[k + g * 4 + 1].Text)
                    break;
                all[k + g * 4] = all[k + g * 4 + 1];
            }
            all[k + g * 4].Text = 0;
            k = 0;
            head->CreatedAtMS = gTimeMs;
        }
    }
    if (gOnscreenTimers[0].Text && gTimeMs > gOnscreenTimers[0].VisibleTime + gOnscreenTimers[0].CreatedAtMS) {
        unsigned now = gTimeMs;
        gOnscreenTimers[0].Text = 0;
        for (; k < 7; k++) {
            if (!gOnscreenTimers[k + 1].Text)
                break;
            gOnscreenTimers[k] = gOnscreenTimers[k + 1];
        }
        gOnscreenTimers[k].Text = 0;
        gOnscreenTimers[0].CreatedAtMS = now;
        if (gOnscreenTimers[0].Text && gOnscreenTimers[0].PreviousBrief)
            AddToBrief(gOnscreenTimers[0].Text, gOnscreenTimers[0].num[0], gOnscreenTimers[0].num[1], gOnscreenTimers[0].num[2],
                       gOnscreenTimers[0].num[3], gOnscreenTimers[0].num[4], gOnscreenTimers[0].num[5], gOnscreenTimers[0].StringToInsert);
    }
}

// 0x6cc9a0
void Func_6cc9a0(char all) {
    char s[400];
    if (all) {
        tMessage* m = gBigMessages[0];
        unsigned short i = 0;
        do {
            InsertNumbers(m->Text, m->num[0], m->num[1], m->num[2], m->num[3], m->num[4], m->num[5], s);
            InsertString(s, m->StringToInsert);
            ExpandKeyTokens(s);
            SetBigMessage(s, i);
            i++;
            m += 4;
        } while (i < 7);
    }
    if (all == gDrawSubtitlesBeforeFade) {
        InsertNumbers(gOnscreenTimers[0].Text, gOnscreenTimers[0].num[0], gOnscreenTimers[0].num[1], gOnscreenTimers[0].num[2],
                      gOnscreenTimers[0].num[3], gOnscreenTimers[0].num[4], gOnscreenTimers[0].num[5], s);
        InsertString(s, gOnscreenTimers[0].StringToInsert);
        ExpandKeyTokens(s);
        SetHudMessage(s);
    }
}

// text queued in the first free of the 8 message slots (numbers -1); the first slot starts now and, with
// brief, goes to the brief list
// 0x6ccaa0
void PrintMessageNow(const char* text, int time, short style, char brief) {
    char buf[0x320];
    GxtStrncpy(buf, text, 0x190);
    ExpandKeyTokens(buf);
    for (char* p = buf; *p; p++) // sic: strlen(buf), result unused
        ;
    short i;
    for (i = 0; i < 8; i++)
        if (!gOnscreenTimers[i].Text)
            break;
    if (i >= 8)
        return;
    gOnscreenTimers[i].Flags = style;
    gOnscreenTimers[i].VisibleTime = time;
    gOnscreenTimers[i].CreatedAtMS = gTimeMs;
    gOnscreenTimers[i].num[0] = -1;
    gOnscreenTimers[i].num[1] = -1;
    gOnscreenTimers[i].num[2] = -1;
    gOnscreenTimers[i].num[3] = -1;
    gOnscreenTimers[i].num[4] = -1;
    gOnscreenTimers[i].num[5] = -1;
    gOnscreenTimers[i].Text = (char*)text;
    gOnscreenTimers[i].StringToInsert = 0;
    gOnscreenTimers[i].PreviousBrief = brief;
    if (i == 0 && brief)
        AddToBrief(gOnscreenTimers[0].Text, gOnscreenTimers[0].num[0], gOnscreenTimers[0].num[1], gOnscreenTimers[0].num[2],
                   gOnscreenTimers[0].num[3], gOnscreenTimers[0].num[4], gOnscreenTimers[0].num[5], gOnscreenTimers[0].StringToInsert);
}

// Reads size bytes into a new array; with skipRead set nothing is read (sic: bytes stay garbage).
// shows text now in the brief slot (0xca7340): duration, flag, optionally also in the brief list
// 0x6ccbd0
void PrintMessage(char* text, unsigned duration, short flag, char addToBrief) {
    char buf[0x320];
    GxtStrncpy(buf, text, 400);
    ExpandKeyTokens(buf);
    for (char* c = buf; *c; c++);
    gOnscreenTimers[0].CreatedAtMS = gTimeMs;
    gOnscreenTimers[0].VisibleTime = duration;
    gOnscreenTimers[0].Text = text;
    gOnscreenTimers[0].Flags = flag;
    gOnscreenTimers[0].num[0] = -1;
    gOnscreenTimers[0].num[1] = -1;
    gOnscreenTimers[0].num[2] = -1;
    gOnscreenTimers[0].num[3] = -1;
    gOnscreenTimers[0].num[4] = -1;
    gOnscreenTimers[0].num[5] = -1;
    gOnscreenTimers[0].StringToInsert = 0;
    gOnscreenTimers[0].PreviousBrief = addToBrief;
    if (addToBrief)
        AddToBrief(text, -1, -1, -1, -1, -1, -1, 0);
}

// big message: text into group style's first slot (0xca74c0), from now for time ms (numbers -1)
// 0x6ccc90
void PrintBig(const char* text, unsigned time, unsigned short style) {
    char buf[0x320];
    GxtStrncpy(buf, text, 0x190);
    ExpandKeyTokens(buf);
    for (char* c = buf; *c; c++);
    gBigMessages[style][0].Flags = 0;
    gBigMessages[style][0].VisibleTime = time;
    gBigMessages[style][0].Text = (char*)text;
    gBigMessages[style][0].CreatedAtMS = gTimeMs;
    gBigMessages[style][0].num[0] = -1;
    gBigMessages[style][0].num[1] = -1;
    gBigMessages[style][0].num[2] = -1;
    gBigMessages[style][0].num[3] = -1;
    gBigMessages[style][0].num[4] = -1;
    gBigMessages[style][0].num[5] = -1;
    gBigMessages[style][0].StringToInsert = 0;
}

// 0x6ccf10
void CKeyArray::Update(uintptr_t base) {
    Key* key = m_data;
    for (unsigned i = 0; i < m_size; ++i, ++key)
        key->offset += base;
}

// Binary search for hash in keys[lo..hi] (sorted by hash); NULL if absent.
// 0x6ccf30
CKeyArray::Key* CKeyArray::BinarySearch(unsigned hash, Key* entries, short lo, short hi) {
    while (lo <= hi) {
        unsigned short mid = (lo + hi) / 2;
        if (hash == entries[mid].hash)
            return &entries[mid];
        if (hash <= entries[mid].hash)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return 0;
}

// 0x6cd030
void CMissionTextOffsets::Load(unsigned size, FILE* f, int* offset, int unused) {
    unsigned n = size / 12;
    for (unsigned short i = 0; i < n; i++) {
        Entry* e = &m_offsets[i];
        char* name = e->name;
        int k = 8;
        do {
            unsigned char b;
            FileRead(f, &b, 1);
            *name++ = b;
            (*offset)++;
        } while (--k);
        int value;
        char* p = (char*)&value;
        int m = 4;
        do {
            FileRead(f, p++, 1);
            (*offset)++;
        } while (--m);
        e->offset = value;
    }
    m_size = (unsigned short)n;
}

// Game text (from byte skip on) to ANSI in a static buffer, at most 255 chars: the game's
// accented-letter codes 0x80..0xcf are mapped to Latin-1, anything above to '#'. Name from behaviour.
// 0x6cd190
char* GxtToAnsi(const char* text, unsigned char skip) {
    int i = 0;
    unsigned char* p = (unsigned char*)text;
    if (skip > 0)
        p += skip;
    if (p) {
        intptr_t off = (intptr_t)gGxtAnsiBuf - (intptr_t)p; // output index from the input pointer, as the original does
        do {
            if (i >= 255)
                break;
            unsigned char c = *p;
            if (!c)
                break;
            if (c >= 0x80) {
                if (c <= 0x83) c += 0x40;
                else if (c >= 0x84 && c <= 0x8d) c += 0x42;
                else if (c >= 0x8e && c <= 0x91) c += 0x44;
                else if (c >= 0x92 && c <= 0x95) c += 0x47;
                else if (c >= 0x96 && c <= 0x9a) c += 0x49;
                else if (c >= 0x9b && c <= 0xa4) c += 0x4b;
                else if (c >= 0xa5 && c <= 0xa8) c += 0x4d;
                else if (c >= 0xa9 && c <= 0xcc) c += 0x50;
                else if (c == 0xcd) {
                    p[off] = 0xd1;
                    goto next;
                } else if (c == 0xce) {
                    p[off] = 0xf1;
                    goto next;
                } else c = c == 0xcf ? 0xbf : '#';
            }
            p[off] = c;
        next:
            p++;
            i++;
        } while (p);
    }
    gGxtAnsiBuf[i] = 0;
    return gGxtAnsiBuf;
}

// 0x6cd2e0
void GxtCopy(char* out, const char* in) {
    while (*in)
        *out++ = *in++;
    *out = 0;
}

// 0x6cd580
void CText::GetNameOfLoadedMissionText(char* out) {
    strcpy(out, m_szMissionName);
}

// the mission's TKEY / TDAT pair from the language's GXT file (TABL entry `name`) into the
// mission tables; nothing when the name is not in the TABL
// 0x6cd5a0
void CText::LoadMissionText(const char* name) {
    if (gMissionPackGame)
        return;
    ClearPrintsAndBriefs(true);
    if (m_MissionKeyArray.m_data) {
        delete[] m_MissionKeyArray.m_data;
        m_MissionKeyArray.m_data = 0;
    }
    m_MissionKeyArray.m_size = 0;
    if (m_MissionText.m_data) {
        delete[] m_MissionText.m_data;
        m_MissionText.m_data = 0;
    }
    m_MissionText.m_size = 0;
    m_bIsMissionPackLoaded = 0;
    memset(m_szMissionName, 0, sizeof(m_szMissionName));
    bool found = false, gotKeys = false, gotData = false;
    unsigned short len = (unsigned short)strlen(name);
    unsigned short i = 0;
    while (i < m_MissionTextOffsets.m_size) {
        if (found)
            break;
        const char* e = m_MissionTextOffsets.m_offsets[i].name;
        if ((unsigned short)strlen(e) == len && !strncmp(e, name, len))
            found = true;
        else
            i++;
    }
    if (!found)
        return;
    SetWorkDir("TEXT");
    char file[20];
    switch (gMenu.m_PrefsLanguage) {
        case 0: strcpy(file, "AMERICAN.GXT"); break;
        case 1: strcpy(file, "FRENCH.GXT"); break;
        case 2: strcpy(file, "GERMAN.GXT"); break;
        case 3: strcpy(file, "ITALIAN.GXT"); break;
        case 4: strcpy(file, "SPANISH.GXT"); break;
    }
    SuspendCounter();
    int off = m_MissionTextOffsets.m_offsets[(short)i].offset;
    FILE* f = FileOpen(file, "rb");
    FileSeek(f, off, 0);
    char hdr[8];
    for (int n = 0; n < 8; n++)
        FileRead(f, &hdr[n], 1);
    strncmp(hdr, name, 8); // sic: result unused
    while (!gotKeys || !gotData) {
        GxtChunkHeader chunk; // tag, then the size
        unsigned short k = 0;
        char c;
        while (FileRead(f, &c, 1) == 1) {
            chunk.bytes[k++] = c;
            if (k >= 8)
                break;
        }
        unsigned size = chunk.size;
        if (!size)
            continue;
        if (!strncmp(chunk.tag, "TKEY", 4)) {
            m_MissionKeyArray.m_size = size >> 3;
            char* p = new char[(size >> 3) * PORT_KEY_BYTES];
            m_MissionKeyArray.m_data = (CKeyArray::Key*)p;
            for (unsigned j = 0; j < size; j++) {
                char b;
                if (FileRead(f, &b, 1) != 1)
                    break;
                p[j] = b;
            }
#ifdef GTA_PORT
            PortWidenKeys(m_MissionKeyArray.m_data, m_MissionKeyArray.m_size);
#endif
            gotKeys = true;
        } else if (!strncmp(chunk.tag, "TDAT", 4)) {
            m_MissionText.m_size = size;
            m_MissionText.m_data = new char[size];
            for (unsigned j = 0; j < size; j++) {
                char b;
                if (FileRead(f, &b, 1) != 1)
                    break;
                m_MissionText.m_data[j] = b;
            }
            gotData = true;
        } else {
            for (unsigned short j = 0; j < size; j++) {
                char b;
                FileRead(f, &b, 1);
            }
        }
    }
    for (unsigned j = 0; j < m_MissionKeyArray.m_size; j++)
        m_MissionKeyArray.m_data[j].offset += (uintptr_t)m_MissionText.m_data;
    FileClose(f);
    ResumeCounter();
    SetWorkDir("");
    strcpy(m_szMissionName, name);
    m_bIsMissionPackLoaded = 1;
}

// Frees the first table pair; also the mission tables unless keepMissionPack.
// 0x6cd8f0
void CText::Unload(bool keepMissionPack) {
    ClearPrintsAndBriefs(false);
    m_MainKeyArray.Unload();
    m_MainText.Unload();
    m_bCdErrorLoaded = false;
    if (!keepMissionPack) {
        m_MissionKeyArray.Unload();
        m_MissionText.Unload();
        m_bIsMissionPackLoaded = false;
        memset(m_szMissionName, 0, sizeof(m_szMissionName));
    }
}

// Text for a key: main table, then (if loaded) the mission table; else an empty string.
// 0x6cd9d0
char* CKeyArray::Search(const char* key, bool* found) {
    unsigned hash = HashKeyUpper(key);
    CKeyArray::Key* k = BinarySearch(hash, m_data, 0, (unsigned short)(m_size - 1));
    if (!k) {
        *found = false;
        return 0;
    }
    *found = true;
    return k->offset;
}

#pragma function(memcpy)
// 0x6cda20
char* CText::Get(const char* key) {
    char tmp[28];
    if (*key == ' ' || !*key) {
        sprintf(tmp, "");
        memcpy(gMissingText, tmp, 0x19);
        return gMissingText;
    }
    unsigned hash = HashKeyUpper(key);
    CKeyArray::Key* k = m_MainKeyArray.BinarySearch(hash, m_MainKeyArray.m_data, 0, (unsigned short)(m_MainKeyArray.m_size - 1));
    if (!k) {
        bool found = false;
#ifdef GTA_PORT
        if (!strcmp(key, "FED_FSC")) // the port's Fullscreen option: no text in the GXT files
            return (char*)"Fullscreen";
#endif
        if ((gMissionPackGame && m_bIsMissionPackLoaded) || (m_bIsMissionTextOffsetsLoaded && m_bIsMissionPackLoaded)) {
            char* t = m_MissionKeyArray.Search(key, &found);
            if (found)
                return t;
        }
        sprintf(tmp, "");
        memcpy(gMissingText, tmp, 0x19);
        return gMissingText;
    }
    return k->offset;
}
#pragma intrinsic(memcpy)

// a chunk header (8 bytes) read; false at the end of the file
// 0x6cd310
bool __stdcall ReadChunkHeader(char* out, FILE* f, int* offset, int skipRead) {
    int r = skipRead; // the original reads the argument as a dword here and as a byte below
    char c;
    for (unsigned short i = 0; i < 8; i++) {
        if (!(char)skipRead)
            r = FileRead(f, &c, 1);
        if (r != 1)
            return false;
        out[i] = c;
        (*offset)++;
    }
    return true;
}

// Loads TEXT\<language>.GXT: two 16-bit header words, then chunks (4-char tag, 32-bit size) until
// both TKEY and TDAT have been read; TABL goes to +0x12c, other chunks are skipped byte by byte.
// Names from the strings. Then the "CDERROR" text and an optional wait loop on 0xc33938.
// 0x6cdba0
void CText::Load(bool keepMissionPack) {
    char name[20];
    GxtChunkHeader hdr;
    int offset;
    unsigned char skip;
    short version;
    bool gotKeys = false, gotData = false;
    m_bIsMissionTextOffsetsLoaded = false;
    Unload(keepMissionPack);
    SetWorkDir("TEXT");
    switch (gMenu.m_PrefsLanguage) {
        case 0: sprintf(name, "AMERICAN.GXT"); break;
        case 1: sprintf(name, "FRENCH.GXT"); break;
        case 2: sprintf(name, "GERMAN.GXT"); break;
        case 3: sprintf(name, "ITALIAN.GXT"); break;
        case 4: sprintf(name, "SPANISH.GXT"); break;
    }
    FILE* f = FileOpen(name, "rb");
    FileRead(f, &version, 2);
    FileRead(f, &version, 2);
    offset = 4;
    while (!gotKeys || !gotData) {
        ReadChunkHeader(hdr.bytes, f, &offset, false);
        if (!hdr.size)
            continue;
        if (strncmp(hdr.tag, "TABL", 4) == 0) {
            m_MissionTextOffsets.Load(hdr.size, f, &offset, 0x58000);
            m_bIsMissionTextOffsetsLoaded = true;
        } else if (strncmp(hdr.tag, "TKEY", 4) == 0) {
            m_MainKeyArray.Load(hdr.size, f, &offset, false);
            gotKeys = true;
        } else if (strncmp(hdr.tag, "TDAT", 4) == 0) {
            m_MainText.Load(hdr.size, f, &offset, false);
            gotData = true;
        } else {
            for (unsigned short i = 0; i < hdr.size; i++) {
                FileRead(f, &skip, 1);
                offset++;
            }
        }
    }
    m_MainKeyArray.Update((uintptr_t)m_MainText.m_data);
    FileClose(f);
    strcpy(m_szCdErrorText, GxtToAnsi(gText.Get("CDERROR"), 0));
    m_bCdErrorLoaded = true;
    SetWorkDir("");
    if (!keepMissionPack && gMissionPackGame && !m_bIsMissionPackLoaded) {
        while (!m_bIsMissionPackLoaded && gMissionPackGame > 0) {
            if (gMenu.CheckMissionPackValidMenu()) {
                SuspendCounter();
                LoadMissionPackText();
                SetWorkDir("");
                ResumeCounter();
            }
        }
    }
}

// 0x6cde20
int CRecordTable::Func_6cde20(int a0) { return field_10 + (a0 + a0 * 8) * 4; }

// 0x6cde50
bool CHandlingMgr::HasFrontWheelDrive(unsigned char i) { return m_aVehicleHandling[i].m_transmissionData.m_nDriveType != 'R'; }

// 0x6cde70
bool CHandlingMgr::HasRearWheelDrive(unsigned char i) { return m_aVehicleHandling[i].m_transmissionData.m_nDriveType != 'F'; }

// 0x6cde90
CDamageManager* CDamageManager::Func_6cde90() {
    Reset();
    m_fWheelDamageEffect = 0.5f; // the leading float (+0x0)
    return this;
}

// 0x6cdef0
void CParamBlock::Func_6cdef0(float a0, float a1, unsigned char a2, char a3, short a4) {
    field_0 = a0;
    field_4 = a1;
    field_a = a3;
    field_8 = a2 + a4;
}

// 0x6cdf50
void CParamBlock::Func_6cdf50(float a0, float a1, float a2, float a3) {
    field_0 = a0;
    field_4 = a1;
    field_c = a2;
    field_10 = a3;
}

// 0x6cdf70
CParamBlock* CParamBlock::Func_6cdf70(CParamBlock* p0, CParamBlock* p1, CParamBlock* p2, CParamBlock* p3) {
    p0->field_0 = field_0;
    p1->field_0 = field_4;
    p2->field_0 = field_c;
    p3->field_0 = field_10;
    return p2;
}

// text split into up to 8 lines of about width characters (at spaces, which become ends)
// 0x6cb780
void Func_6cb780(short width, char* text, char** lines) {
    short n = 0;
    short pos = 0;
    short len = (short)strlen(text);
    while (pos < len) {
        if (n >= 8)
            return;
        lines[n] = text + pos;
        n++;
        if (len <= width + pos)
            return;
        short end = pos + width;
        while (text[end] != ' ')
            end--;
        text[end] = 0;
        pos = end + 1;
    }
}

static inline void SetBig_6cb(int i, char* text, int time, short flags, int n1, int n2, int n3, int n4, int n5, int n6, const char* str, char brief) {
    gOnscreenTimers[i].Text = text;
    gOnscreenTimers[i].Flags = flags;
    gOnscreenTimers[i].VisibleTime = time;
    gOnscreenTimers[i].CreatedAtMS = gTimeMs;
    gOnscreenTimers[i].num[0] = n1;
    gOnscreenTimers[i].num[1] = n2;
    gOnscreenTimers[i].num[2] = n3;
    gOnscreenTimers[i].num[3] = n4;
    gOnscreenTimers[i].num[4] = n5;
    gOnscreenTimers[i].num[5] = n6;
    gOnscreenTimers[i].StringToInsert = (char*)str;
    gOnscreenTimers[i].PreviousBrief = brief;
}

// a message with numbers queued (8 entries), added to the brief when first
// 0x6cbe50
void Func_6cbe50(char* text, int time, short flags, int n1, int n2, int n3, int n4, int n5, int n6, char brief) {
    char buf[800];
    InsertNumbers(text, n1, n2, n3, n4, n5, n6, buf);
    ExpandKeyTokens(buf);
    for (char* p = buf; *p; p++) // sic: strlen(buf), result unused
        ;
    for (short i = 0; i < 8; i++) {
        if (!gOnscreenTimers[i].Text) {
            if (i < 8) {
                SetBig_6cb(i, text, time, flags, n1, n2, n3, n4, n5, n6, 0, brief);
                if (i == 0 && brief)
                    AddToBrief(gOnscreenTimers[0].Text, gOnscreenTimers[0].num[0], gOnscreenTimers[0].num[1], gOnscreenTimers[0].num[2],
                               gOnscreenTimers[0].num[3], gOnscreenTimers[0].num[4], gOnscreenTimers[0].num[5], gOnscreenTimers[0].StringToInsert);
            }
            return;
        }
    }
}

// a big message with numbers queued in its style's 4 entries
// 0x6cc150
void Func_6cc150(char* text, int time, unsigned short style, int n1, int n2, int n3, int n4, int n5, int n6) {
    char buf[800];
    InsertNumbers(text, n1, n2, n3, n4, n5, n6, buf);
    ExpandKeyTokens(buf);
    for (char* p = buf; *p; p++) // sic: strlen(buf), result unused
        ;
    for (short i = 0; i < 4; i++) {
        if (!gBigMessages[style][i].Text) {
            if (i < 4) {
                gBigMessages[style][i].Text = text;
                gBigMessages[style][i].Flags = 0;
                gBigMessages[style][i].VisibleTime = time;
                gBigMessages[style][i].CreatedAtMS = gTimeMs;
                gBigMessages[style][i].num[0] = n1;
                gBigMessages[style][i].num[1] = n2;
                gBigMessages[style][i].num[2] = n3;
                gBigMessages[style][i].num[3] = n4;
                gBigMessages[style][i].num[4] = n5;
                gBigMessages[style][i].num[5] = n6;
                gBigMessages[style][i].StringToInsert = 0;
            }
            return;
        }
    }
}

// a message with a string queued
// 0x6cc250
void Func_6cc250(char* text, int time, short flags, const char* str, char brief) {
    char buf[0x320];
    GxtStrncpy(buf, text, 0x190);
    InsertString(buf, str);
    ExpandKeyTokens(buf);
    for (char* p = buf; *p; p++) // sic: strlen(buf), result unused
        ;
    for (short i = 0; i < 8; i++) {
        if (!gOnscreenTimers[i].Text) {
            if (i < 8) {
                SetBig_6cb(i, text, time, flags, -1, -1, -1, -1, -1, -1, str, brief);
                if (i == 0 && brief)
                    AddToBrief(gOnscreenTimers[0].Text, gOnscreenTimers[0].num[0], gOnscreenTimers[0].num[1], gOnscreenTimers[0].num[2],
                               gOnscreenTimers[0].num[3], gOnscreenTimers[0].num[4], gOnscreenTimers[0].num[5], gOnscreenTimers[0].StringToInsert);
            }
            return;
        }
    }
}

// the same, shown now (entry 0)
// 0x6cc390
void ShowBigMessage(char* text, int time, short flags, const char* str, char brief) {
    char buf[0x320];
    GxtStrncpy(buf, text, 0x190);
    InsertString(buf, str);
    ExpandKeyTokens(buf);
    for (char* p = buf; *p; p++) // sic: strlen(buf), result unused
        ;
    SetBig_6cb(0, text, time, flags, -1, -1, -1, -1, -1, -1, str, brief);
    if (brief)
        AddToBrief(text, -1, -1, -1, -1, -1, -1, str);
}

// every queued big message with this text removed (the others move up; the first restarts its time)
// 0x6cc5e0
void RemoveBigMessage(char* text) {
    bool again;
    do {
        bool found = false;
        again = false;
        unsigned short i = 0;
        short style = 0;
        do {
            if (i > 3)
                break;
            if (found)
                break;
            char* t = gBigMessages[style][i].Text;
            if (t && *t == *text) {
                const char* a = t;
                ptrdiff_t d = text - t;
                char c;
                do {
                    if (found)
                        break;
                    a++;
                    c = a[d];
                    if (!c && !*a) {
                        found = true;
                        again = true;
                    }
                } while (*a == c);
            }
            if (!found) {
                i++;
                if (i == 4) {
                    i = 0;
                    style++;
                }
            }
        } while (style < 7);
        if (found) {
            if (i == 0) {
                gBigMessages[style][0].Text = 0;
                for (i = 0; i < 3 && gBigMessages[style][i + 1].Text; i++)
                    gBigMessages[style][i] = gBigMessages[style][i + 1];
                gBigMessages[style][i].Text = 0;
                gBigMessages[style][0].CreatedAtMS = gTimeMs;
            } else {
                gBigMessages[style][i].Text = 0;
                for (; i < 3 && gBigMessages[style][i + 1].Text; i++)
                    gBigMessages[style][i] = gBigMessages[style][i + 1];
                gBigMessages[style][i].Text = 0;
            }
        }
    } while (again);
}

// a big message queued in its style's 4 entries
// 0x6ccd40
void Func_6ccd40(char* text, int time, unsigned short style) {
    char buf[0x320];
    GxtStrncpy(buf, text, 0x190);
    ExpandKeyTokens(buf);
    for (char* p = buf; *p; p++) // sic: strlen(buf), result unused
        ;
    for (short i = 0; i < 4; i++) {
        if (!gBigMessages[style][i].Text) {
            if (i < 4) {
                gBigMessages[style][i].Text = text;
                gBigMessages[style][i].Flags = 0;
                gBigMessages[style][i].VisibleTime = time;
                gBigMessages[style][i].CreatedAtMS = gTimeMs;
                gBigMessages[style][i].num[0] = -1;
                gBigMessages[style][i].num[1] = -1;
                gBigMessages[style][i].num[2] = -1;
                gBigMessages[style][i].num[3] = -1;
                gBigMessages[style][i].num[4] = -1;
                gBigMessages[style][i].num[5] = -1;
                gBigMessages[style][i].StringToInsert = 0;
            }
            return;
        }
    }
}

// 0x6cd0f0
unsigned char CText::GetUpperCase(unsigned char c) {
    switch (m_nLangCode) {
        case 'e':
            if ((unsigned char)(c - 'a') <= 25)
                return c - 0x20;
            break;
        case 'f':
            if ((unsigned char)(c - 'a') <= 25)
                return c - 0x20;
            if ((unsigned char)(c + 0x80) <= 0x7f)
                return gUpperCaseFrench_9498c8[c - 0x80];
            break;
        case 'g':
        case 'i':
        case 's':
            if ((unsigned char)(c - 'a') <= 25)
                return c - 0x20;
            if ((unsigned char)(c + 0x80) <= 0x7f)
                c = gUpperCase_949848[c - 0x80];
            break;
    }
    return c;
}

// the text with '/', '*', '?' and non-ASCII made spaces (static buffer)
// 0x6cd280
char* Func_6cd280(const unsigned char* s) {
    int n = 0;
    if (s) {
        do {
            if (n > 0xff || !*s)
                break;
            unsigned char c = *s;
            if (c < 0x7f && c != '/' && c != '*' && c != '?')
                g_ca7f78[n] = c;
            else
                g_ca7f78[n] = ' ';
            n++;
        } while (++s);
    }
    g_ca7f78[n] = 0;
    return g_ca7f78;
}

// sic: the mission pack file is left open, even on a failed read.
// 0x6cd370
void CText::LoadMissionPackText() {
    ClearPrintsAndBriefs(true);
    SetWorkDir("");
    m_MissionKeyArray.Unload();
    m_MissionText.Unload();
    m_bIsMissionPackLoaded = false;
    bool gotKeys = false, gotData = false;
    memset(m_szMissionName, 0, sizeof(m_szMissionName));
    SetUserFilesWorkDir();
    char file[50];
    sprintf(file, "MPACK//MPACK%d//TEXT.GXT", gMissionPackGame);
    FILE* f = FileOpen(file, "rb");
    if ((intptr_t)f <= 0) {
        m_bIsMissionPackLoaded = false;
        return;
    }
    short version;
    if (FileRead(f, &version, 2) != 2) {
        m_bIsMissionPackLoaded = false;
        return;
    }
    if (FileRead(f, &version, 2) != 2) {
        m_bIsMissionPackLoaded = false;
        return;
    }
    int offset = 4;
    while (!gotKeys || !gotData) {
        GxtChunkHeader chunk; // tag, then the size
        if (!ReadChunkHeader(chunk.bytes, f, &offset, false)) {
            m_bIsMissionPackLoaded = false;
            return;
        }
        if (!chunk.size)
            continue;
        if (!strncmp(chunk.tag, "TKEY", 4)) {
            m_MissionKeyArray.Load(chunk.size, f, &offset, false);
            gotKeys = true;
        } else if (!strncmp(chunk.tag, "TDAT", 4)) {
            m_MissionText.Load(chunk.size, f, &offset, false);
            gotData = true;
        } else {
            for (unsigned short j = 0; j < chunk.size; j++) {
                char b;
                if (FileRead(f, &b, 1) != 1) {
                    m_bIsMissionPackLoaded = false;
                    return;
                }
                offset++;
            }
        }
    }
    m_MissionKeyArray.Update((uintptr_t)m_MissionText.m_data);
    strcpy(m_szMissionName, "MPNAME");
    m_bIsMissionPackLoaded = true;
}

// 0x6cdb40
CText::~CText() {}

// 0x6cdeb0
void CVehicle::SetF2ndSteerAngle(float a0) { m_f2ndSteerAngle = a0; }

// 0x6cdec0
float CVehicle::GetF2ndSteerAngle() { return m_f2ndSteerAngle; }
