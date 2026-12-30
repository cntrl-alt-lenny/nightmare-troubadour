typedef unsigned short u16;

typedef struct SoundEntry {
    char pad0[0x27];
    char unk27;
    char pad28;
    char unk29;
    char pad2a[4];
    char unk2e;
    char unk2f;
    char pad30[4];
    int unk34;
    char pad38[0x14];
    u16 unk4c;
    char pad4e[6];
    char unk54;
    char pad55[3];
} SoundEntry;

extern int func_0202d1d0(int arg0, int arg1, int arg2);

int func_0202ce40(SoundEntry *entry, int mode, int arg2, int arg3, int arg4) {
    u16 flags;

    entry->unk2e = arg2;
    /* Written twice in the original. */
    entry->unk2f = arg3;
    entry->unk2f = arg4;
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
            entry->unk29 = 0;
            func_0202d1d0(entry->unk34, entry->unk27, arg2);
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
