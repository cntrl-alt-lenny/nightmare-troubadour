#include "game/sound_entry.h"
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

extern SoundEntry *func_0202d3b4(u32 id);
extern int func_0202ca10(SoundRamp *ramp, int target, int frames);
extern void NNS_SndPlayerSetTrackPitch(SndHandle *handle, unsigned int trackMask, int pitch);

int func_0202d03c(u32 id, int target, int frames, int relative) {
    SoundEntry *entry = func_0202d3b4(id);

    if (entry == 0) {
        return 0;
    }
    if (((entry->id >> 20) & 0xf) == 4) {
        return 0;
    }
    if (relative != 0) {
        target += entry->unkc.unk10;
    }
    if (frames != 0) {
        func_0202ca10(&entry->unkc.unk4, target, frames);
    } else {
        entry->unkc.unk10 = target;
        if ((entry->unk4c & 0x6000) == 0) {
            NNS_SndPlayerSetTrackPitch(&entry->handle, 0xffff, target);
        }
    }
    return 1;
}
