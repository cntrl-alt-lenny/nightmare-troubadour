#include "game/sound_entry.h"
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

extern void func_0202cae4(SoundRamp *ramp, int value);

void func_0202e118(SoundEntry *entry, u32 id) {
    SoundParams *params;

    entry->unk38 = 0;
    entry->unk0 = 0;
    func_0202cae4(&entry->unk40, 127);
    entry->id = id;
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
