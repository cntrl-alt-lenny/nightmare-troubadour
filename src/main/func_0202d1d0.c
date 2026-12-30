typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct StreamPlayer StreamPlayer;
typedef struct WaveChannel WaveChannel;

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
    WaveChannel *unk8;
    char padc[0x1b];
    signed char unk27;
    char pad28[0xc];
    u32 unk34;
    char pad38[8];
    SoundRamp unk40;
    u16 unk4c;
    signed char unk4e;
    char pad4f[9];
} SoundEntry;

extern SoundEntry *func_0202d3b4(u32 id);
extern int func_0202d28c(SoundEntry *entry);
extern int func_0202ca10(SoundRamp *ramp, int target, int frames);
extern void NNS_SndWaveOutSetVolume(WaveChannel *self, int arg);
extern void func_0203176c(StreamPlayer *player, int volume, int frames);
extern void NNS_SndPlayerMoveVolume(SndHandle *handle, int volume, int frames);

int func_0202d1d0(u32 id, int volume, int frames) {
    SoundEntry *entry = func_0202d3b4(id);
    u32 kind;

    if (entry == 0) {
        return 0;
    }
    entry->unk27 = volume;
    kind = (entry->unk34 >> 20) & 0xf;
    if (kind == 5) {
        volume = func_0202d28c(entry);
        func_0202ca10(&entry->unk40, volume, frames);
        if (frames == 0) {
            NNS_SndWaveOutSetVolume(entry->unk8, volume);
        }
        return 1;
    }
    if ((entry->unk4c & 0x6000) == 0) {
        if (kind == 4) {
            func_0203176c(entry->unk4.player, func_0202d28c(entry), frames);
        } else {
            NNS_SndPlayerMoveVolume(&entry->unk4, func_0202d28c(entry), frames);
        }
    }
    return 1;
}
