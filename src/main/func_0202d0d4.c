#include "game/sound_entry.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundStreamPlayer SoundStreamPlayer;

extern SoundEntry *func_0202d3b4(u32 id);
extern void func_020317c0(SoundStreamPlayer *player, int target, int frames);
extern void NNS_SndWaveOutSetPan(WaveChannel *self, int arg);
extern void Snd_SetHandleTrackPan(SndHandle *handle, unsigned int trackMask, int pan);

int func_0202d0d4(u32 id, u32 pan, int frames) {
    SoundEntry *entry = func_0202d3b4(id);
    int value;

    if (entry == 0) {
        return 0;
    }
    entry->unkc.unk1a = pan;
    if (entry->unk4c & 0x6000) {
        return 1;
    }
    switch ((entry->id >> 20) & 0xf) {
    case 4:
        func_020317c0(entry->streamHandle.player, pan, frames);
        break;
    case 5:
        NNS_SndWaveOutSetPan(entry->unk8, pan);
        break;
    default:
        if (data_021ab734[entry->id & 0xffff].unk7 & 0x40) {
            value = 0;
            if (pan > 0x40) {
                value = (pan - 0x40) * 2 + 1;
            }
            Snd_SetHandleTrackPan(&entry->handle, 1, value);
            value = 0x7f;
            if (pan < 0x40) {
                value = pan * 2 - 0x7f;
            }
            Snd_SetHandleTrackPan(&entry->handle, 2, value);
        } else {
            Snd_SetHandleTrackPan(&entry->handle, 0xffff, pan);
        }
        break;
    }
    return 1;
}
