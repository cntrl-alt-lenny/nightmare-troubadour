typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundRamp {
    int current;
    int target;
    s16 step;
    s16 frames;
} SoundRamp;

typedef struct SndHandle {
    void *player;
} SndHandle;

typedef struct SoundEntry {
    char pad0[4];
    SndHandle unk4;
    char pad8[8];
    SoundRamp unk10;
    s16 unk1c;
    char pad1e[0x16];
    u32 unk34;
    char pad38[0x14];
    u16 unk4c;
    signed char unk4e;
    char pad4f[9];
} SoundEntry;

extern SoundEntry *func_0202d3b4(u32 id);
extern int func_0202ca10(SoundRamp *ramp, int target, int frames);
extern void NNS_SndPlayerSetTrackPitch(SndHandle *handle, unsigned int trackMask, int pitch);

int func_0202d03c(u32 id, int target, int frames, int relative) {
    SoundEntry *entry = func_0202d3b4(id);

    if (entry == 0) {
        return 0;
    }
    if (((entry->unk34 >> 20) & 0xf) == 4) {
        return 0;
    }
    if (relative != 0) {
        target += entry->unk1c;
    }
    if (frames != 0) {
        func_0202ca10(&entry->unk10, target, frames);
    } else {
        entry->unk1c = target;
        if ((entry->unk4c & 0x6000) == 0) {
            NNS_SndPlayerSetTrackPitch(&entry->unk4, 0xffff, target);
        }
    }
    return 1;
}
