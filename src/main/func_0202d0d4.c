typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct StreamPlayer StreamPlayer;
typedef struct WaveChannel WaveChannel;

typedef struct SndHandle {
    void *player;
} SndHandle;

typedef struct SoundEntry {
    char pad0[4];
    SndHandle unk4;
    WaveChannel *unk8;
    char padc[0x1a];
    u8 unk26;
    char pad27[0xd];
    u32 unk34;
    char pad38[0x14];
    u16 unk4c;
    signed char unk4e;
    char pad4f[9];
} SoundEntry;

typedef struct {
    u8 unk0;
    u8 unk1;
    char pad2[5];
    u8 unk7;
} Unk021ab734;

extern Unk021ab734 *data_021ab734;
extern SoundEntry *func_0202d3b4(u32 id);
extern void func_020317c0(StreamPlayer *player, int target, int frames);
extern void NNS_SndWaveOutSetPan(WaveChannel *self, int arg);
extern void Snd_SetHandleTrackPan(SndHandle *handle, unsigned int trackMask, int pan);

int func_0202d0d4(u32 id, u32 pan, int frames) {
    SoundEntry *entry = func_0202d3b4(id);
    int value;

    if (entry == 0) {
        return 0;
    }
    entry->unk26 = pan;
    if (entry->unk4c & 0x6000) {
        return 1;
    }
    switch ((entry->unk34 >> 20) & 0xf) {
    case 4:
        func_020317c0(entry->unk4.player, pan, frames);
        break;
    case 5:
        NNS_SndWaveOutSetPan(entry->unk8, pan);
        break;
    default:
        if (data_021ab734[entry->unk34 & 0xffff].unk7 & 0x40) {
            value = 0;
            if (pan > 0x40) {
                value = (pan - 0x40) * 2 + 1;
            }
            Snd_SetHandleTrackPan(&entry->unk4, 1, value);
            value = 0x7f;
            if (pan < 0x40) {
                value = pan * 2 - 0x7f;
            }
            Snd_SetHandleTrackPan(&entry->unk4, 2, value);
        } else {
            Snd_SetHandleTrackPan(&entry->unk4, 0xffff, pan);
        }
        break;
    }
    return 1;
}
