typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SndSeqPlayer SndSeqPlayer;
typedef struct StreamPlayer StreamPlayer;
typedef struct WaveChannel WaveChannel;

typedef struct SndHandle {
    SndSeqPlayer *player;
} SndHandle;

typedef struct StreamHandle {
    StreamPlayer *player;
} StreamHandle;

typedef struct SoundRamp {
    int current;
    int target;
    s16 step;
    s16 frames;
} SoundRamp;

typedef struct SoundEntry {
    void *unk0;
    union {
        SndHandle seq;
        StreamHandle stream;
    } unk4;
    void *unk8;
    int unkc;
    char pad10[0x24];
    u32 unk34;
    char pad38[8];
    SoundRamp unk40;
    u16 unk4c;
    signed char unk4e;
    char pad4f[2];
    signed char unk51;
    signed char unk52;
    signed char unk53;
    char pad54[4];
} SoundEntry;

extern void func_0203fda0(SndHandle *handle, int frames);
extern void NNS_SndHandleReleaseSeq(SndHandle *handle);
extern void func_0202e7a0(SoundEntry *entry);
extern void func_02031804(StreamHandle *handle, int fadeFrames);
extern void NNS_SndWaveOutStop(WaveChannel *self);
extern void NNS_SndWaveOutFreeChannel(unsigned int *p);
extern void Snd_WaitForChannelStop(WaveChannel *handle);
extern void func_0202dcc4(SoundEntry *entry, int clear);
extern int func_0202d85c(void);
extern void Snd_SetChannelPriority(SndHandle *handle, int priority);
extern int func_0202ca10(SoundRamp *ramp, int target, int frames);

void func_0202e5cc(SoundEntry *entry, int frames) {
    int kind;

    if (entry->unk4e < 0) {
        return;
    }
    if (entry->unk4c & 0x4011) {
        frames = 0;
    }
    entry->unk4c &= ~7;
    kind = (entry->unk34 >> 20) & 0xf;
    if (frames == 0) {
        switch (kind) {
        case 0:
            break;
        case 1:
            func_0203fda0(&entry->unk4.seq, 0);
            NNS_SndHandleReleaseSeq(&entry->unk4.seq);
            func_0202e7a0(entry);
            break;
        case 3:
            func_0203fda0(&entry->unk4.seq, 0);
            NNS_SndHandleReleaseSeq(&entry->unk4.seq);
            func_0202e7a0(entry);
            break;
        case 2:
            func_0203fda0(&entry->unk4.seq, 0);
            NNS_SndHandleReleaseSeq(&entry->unk4.seq);
            func_0202e7a0(entry);
            break;
        case 4:
            func_02031804(&entry->unk4.stream, 0);
            func_0202e7a0(entry);
            break;
        case 5:
            NNS_SndWaveOutStop(entry->unk8);
            NNS_SndWaveOutFreeChannel(entry->unk8);
            Snd_WaitForChannelStop(entry->unk8);
            break;
        }
        func_0202dcc4(entry, 1);
        entry->unk4e = -1;
        entry->unk0 = 0;
        entry->unk51 = entry->unk52 = -1;
        entry->unk53 = -1;
        entry->unk34 = 0;
        entry->unk4c = 0;
        entry->unkc = 0;
        func_0202d85c();
        return;
    }
    if (entry->unk4c & 0x80) {
        return;
    }
    entry->unk4c |= 0x80;
    switch (kind) {
    case 1:
    case 2:
    case 3:
        func_0203fda0(&entry->unk4.seq, frames);
        Snd_SetChannelPriority(&entry->unk4.seq, 0);
        return;
    case 4:
        func_02031804(&entry->unk4.stream, frames);
        return;
    case 5:
        func_0202ca10(&entry->unk40, 0, frames);
        return;
    }
}
