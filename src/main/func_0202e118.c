typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundRamp {
    int current;
    int target;
    s16 step;
    s16 frames;
} SoundRamp;

typedef struct SoundParams {
    int unk0;
    SoundRamp unk4;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1a;
    u8 unk1b;
    u8 unk1c;
    u8 unk1d;
    u8 unk1e;
    u8 unk1f;
    u8 unk20;
} SoundParams;

typedef struct SoundEntry {
    int unk0;
    char pad4[8];
    SoundParams unkc;
    char pad30[4];
    u32 unk34;
    int unk38;
    char pad3c[4];
    SoundRamp unk40;
    u16 unk4c;
    signed char unk4e;
    char pad4f[9];
} SoundEntry;

extern void func_0202cae4(SoundRamp *ramp, int value);

void func_0202e118(SoundEntry *entry, u32 id) {
    SoundParams *params;

    entry->unk38 = 0;
    entry->unk0 = 0;
    func_0202cae4(&entry->unk40, 127);
    entry->unk34 = id;
    entry->unk4c = 0x4000;
    params = &entry->unkc;
    params->unk12 = 0;
    params->unk1a = 64;
    params->unk10 = 0;
    func_0202cae4(&params->unk4, 0);
    params->unk14 = 0;
    params->unk1e = params->unk1f = 0;
    params->unk1b = params->unk1c = params->unk1d = 127;
    params->unk0 = 0;
    params->unk18 = 0;
    params->unk19 = 0;
    params->unk16 = 1;
    params->unk20 = 0;
}
