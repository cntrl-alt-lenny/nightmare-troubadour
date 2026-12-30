#include "game/sound_entry.h"
typedef unsigned short u16;

extern int func_0202d1d0(unsigned int arg0, int arg1, int arg2);

int func_0202ce40(SoundEntry *entry, int mode, int arg2, int arg3, int arg4) {
    u16 flags;

    entry->unkc.unk22 = arg2;
    /* Written twice in the original. */
    entry->unkc.unk23 = arg3;
    entry->unkc.unk23 = arg4;
    flags = entry->unk4c;
    if (mode & 1) {
        if (flags & 0x80) {
            return 0;
        }
        if (flags & 4) {
            return 0;
        }
        if (!(flags & 2)) {
            entry->unk4c = flags | 1;
            entry->unk4c &= ~2;
            if (mode & 0x80) {
                entry->unk4c |= 8;
            }
            entry->unkc.unk1d = 0;
            func_0202d1d0(entry->id, entry->unkc.unk1b, arg2);
            entry->unk54 = 1;
        }
        return 1;
    }
    if (!(flags & 1)) {
        return 0;
    }
    if (!(flags & 4)) {
        entry->unk4c = flags | 4;
        entry->unk4c &= ~2;
        entry->unk54 = 5;
    }
    return 1;
}
