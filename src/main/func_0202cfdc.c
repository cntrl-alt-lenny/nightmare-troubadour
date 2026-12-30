#include "game/sound_entry.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern SoundEntry *func_0202d3b4(u32 id);
extern void Snd_SetTempoRatio(SndHandle *handle, int ratio);

int func_0202cfdc(u32 id, int ratio) {
    SoundEntry *entry = func_0202d3b4(id);

    if (entry == 0) {
        return 0;
    }
    if (((entry->id >> 20) & 0xf) != 1) {
        return 0;
    }
    entry->unkc.unk14 = ratio;
    if ((entry->unk4c & 0x6000) == 0) {
        Snd_SetTempoRatio(&entry->handle, ratio);
    }
    return 1;
}
