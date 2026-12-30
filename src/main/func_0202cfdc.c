typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SndHandle {
    void *player;
} SndHandle;

typedef struct SoundEntry {
    char pad0[4];
    SndHandle unk4;
    char pad8[0x18];
    u16 unk20;
    char pad22[0x12];
    u32 unk34;
    char pad38[0x14];
    u16 unk4c;
    signed char unk4e;
    char pad4f[9];
} SoundEntry;

extern SoundEntry *func_0202d3b4(u32 id);
extern void Snd_SetTempoRatio(SndHandle *handle, int ratio);

int func_0202cfdc(u32 id, int ratio) {
    SoundEntry *entry = func_0202d3b4(id);

    if (entry == 0) {
        return 0;
    }
    if (((entry->unk34 >> 20) & 0xf) != 1) {
        return 0;
    }
    entry->unk20 = ratio;
    if ((entry->unk4c & 0x6000) == 0) {
        Snd_SetTempoRatio(&entry->unk4, ratio);
    }
    return 1;
}
