#include "game/sound.h"

extern SoundEntry *func_0202d3b4(unsigned int id);
extern int func_0202d28c(SoundEntry *entry);
extern int func_0202ca10(SoundRamp *ramp, int target, int frames);
extern void NNS_SndWaveOutSetVolume(WaveChannel *self, int arg);
extern void NNS_SndPlayerMoveVolume(SndHandle *handle, int volume, int frames);

int func_0202d1d0(unsigned int id, int volume, int frames) {
    SoundEntry *entry = func_0202d3b4(id);
    unsigned int kind;

    if (entry == 0) {
        return 0;
    }
    entry->unkc.unk1b = volume;
    kind = (entry->id >> 20) & 0xf;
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
            func_0203176c(entry->stream, func_0202d28c(entry), frames);
        } else {
            NNS_SndPlayerMoveVolume(&entry->handle, func_0202d28c(entry), frames);
        }
    }
    return 1;
}
