typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SndHandle {
    void *player;
} SndHandle;

typedef struct SoundEntry {
    char pad0[4];
    SndHandle unk4;
    char pad8[0x22];
    char unk2a;
    char unk2b;
    char pad2c[8];
    u32 unk34;
    char pad38[0x14];
    u16 unk4c;
    char pad4e[10];
} SoundEntry;

extern SoundEntry *func_0202d3b4(u32 id);
extern void Snd_SetHandleTrackParam26(SndHandle *handle, unsigned int trackMask, int value);
extern void Snd_SetHandleTrackParam25(SndHandle *handle, unsigned int trackMask, int value);

int func_0202cf40(u32 id, int param26, int param25) {
    SoundEntry *entry = func_0202d3b4(id);

    if (entry == 0) {
        return 0;
    }
    if (((entry->unk34 >> 20) & 0xf) == 4) {
        return 0;
    }
    if (param26 >= 0) {
        entry->unk2a = param26;
        if (!(entry->unk4c & 0x6000)) {
            Snd_SetHandleTrackParam26(&entry->unk4, 0xffff, param26);
        }
    }
    if (param25 >= 0) {
        entry->unk2b = param25;
        if (!(entry->unk4c & 0x6000)) {
            Snd_SetHandleTrackParam25(&entry->unk4, 0xffff, param25);
        }
    }
    return 1;
}
