#include "../game/library_objects.h"

typedef unsigned char u8;
extern unsigned short SND_CalcChannelVolume(int v);
extern void SND_SetChannelVolume(int channels, int volume, int volumeHigh);

void func_0203de98(SndStrm *strm, int volume) {
    int v;
    u8 idx;
    int i;

    strm->volume = volume;
    for (i = 0; i < strm->channelCount; i++) {
        idx = strm->channelNo[i];
        v = SND_CalcChannelVolume(strm->volume + gNNS_SndStrmChannels[idx].volumeOffset);
        SND_SetChannelVolume(1 << idx, v & 0xff, v >> 8);
    }
}
