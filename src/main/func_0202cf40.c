#include "game/sound_entry.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern SoundEntry *func_0202d3b4(u32 id);
extern void Snd_SetHandleTrackParam26(SndHandle *handle, unsigned int trackMask, int value);
extern void Snd_SetHandleTrackParam25(SndHandle *handle, unsigned int trackMask, int value);

int func_0202cf40(u32 id, int param26, int param25) {
    SoundEntry *entry = func_0202d3b4(id);

    if (entry == 0) {
        return 0;
    }
    if (((entry->id >> 20) & 0xf) == 4) {
        return 0;
    }
    if (param26 >= 0) {
        entry->unkc.unk1e = param26;
        if (!(entry->unk4c & 0x6000)) {
            Snd_SetHandleTrackParam26(&entry->handle, 0xffff, param26);
        }
    }
    if (param25 >= 0) {
        entry->unkc.unk1f = param25;
        if (!(entry->unk4c & 0x6000)) {
            Snd_SetHandleTrackParam25(&entry->handle, 0xffff, param25);
        }
    }
    return 1;
}
