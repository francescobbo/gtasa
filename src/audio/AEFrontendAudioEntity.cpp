// units.txt row 0x4e98a0 (class CAEFrontendAudioEntity, RTTI; vtable 0x8ad814): its sound callback.
// The class layout is not declared yet; fields by offset.
struct CAESoundF_4e98 { void Func_4fb700(); void Func_4fb740(float x, float y, float z); }; // 0x4fb700 0x4fb740
extern unsigned gTimeInMs_4e98; // 0xc0fd74
struct CFrontendEntity_4e98 { void Vfunc0(CAESoundF_4e98* sound, unsigned short pos); };

// the sound's update (vtable slot 0): the swoosh events 0x1b..0x1e pan from one side to the other
// over 350 ms, events 0x10 / 0x21 stop after 1900 / 100 ms of their start time (+0x90 / +0x94);
// the tracked sound (+0x98) is forgotten when it ends
// 0x4e98a0
void CFrontendEntity_4e98::Vfunc0(CAESoundF_4e98* sound, unsigned short pos) {
    char* self = (char*)this;
    if (!sound)
        return;
    float x, t;
    unsigned end;
    switch (*(int*)((char*)sound + 0xc)) {
    case 0x10:
        if ((short)pos < 1)
            break;
        end = *(unsigned*)(self + 0x90) + 0x76c;
        goto timed;
    case 0x1b:
        if (pos > 0x15e)
            break;
        x = -0.1f;
        t = (float)((short)pos / 350.0);
        t = (float)(t + t - 1.0);
        sound->Func_4fb740(x, 0.0f, t);
        break;
    case 0x1c:
        if (pos > 0x15e)
            break;
        x = -0.1f;
        t = (float)((short)pos / 350.0);
        t = 1.0f - (t + t);
        sound->Func_4fb740(x, 0.0f, t);
        break;
    case 0x1d:
        if (pos > 0x15e)
            break;
        x = 0.1f;
        t = (float)((short)pos / 350.0);
        t = (float)(t + t - 1.0);
        sound->Func_4fb740(x, 0.0f, t);
        break;
    case 0x1e:
        if (pos > 0x15e)
            break;
        x = 0.1f;
        t = (float)((short)pos / 350.0);
        t = 1.0f - (t + t);
        sound->Func_4fb740(x, 0.0f, t);
        break;
    case 0x21:
        if ((short)pos < 1)
            break;
        end = *(unsigned*)(self + 0x94) + 100;
    timed:
        if (end < gTimeInMs_4e98)
            sound->Func_4fb700();
        break;
    }
    if (sound == *(CAESoundF_4e98**)(self + 0x98) && pos == 0xffff) {
        *(void**)(self + 0x98) = 0;
        self[0x7c] = 0;
    }
}
