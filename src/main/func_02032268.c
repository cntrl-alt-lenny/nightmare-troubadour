#include "game/sound.h"
extern signed char data_021acfc0[];
extern void NNS_SndStrmFreeChannel(SndStrm *stream);

void func_02032268(SoundStreamPlayer *player) {
    int channel;

    NNS_SndStrmFreeChannel(&player->stream);
    channel = player->channels[0];
    if (channel < 0xff) {
        data_021acfc0[channel] = 0;
    }
    channel = player->channels[1];
    if (channel < 0xff) {
        data_021acfc0[channel] = 0;
    }
}
