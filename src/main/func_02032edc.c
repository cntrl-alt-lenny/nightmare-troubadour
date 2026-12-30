#include "game/sound.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern SoundStreamPlayer data_021ad2a4[];
extern short data_02067604[];

extern void func_02031830(SoundStreamPlayer *player, int fadeFrames);
extern int Sound_StepLinearRamp(SoundRamp *a);
extern void func_0204003c(SndStrm *strm, int volume);
extern void NNS_SndStrmSetChannelPan(SndStrm *stream, int channel, int pan);

void func_02032edc(void) {
    int i;
    int value;
    SoundStreamPlayer *player = data_021ad2a4;
    int changed;

    for (i = 0; i < 8; i++, player++) {
        if (!(player->flags & 0x8000)) {
            continue;
        }
        if (player->flags & 1) {
            func_02031830(player, 0);
            continue;
        }
        if ((player->flags & 0x2000) || !(player->flags & 0x4000)) {
            continue;
        }
        changed = 0;
        if (Sound_StepLinearRamp(&player->fade)) {
            if ((player->flags & 0x1000) && player->fade.current == 0) {
                func_02031830(player, 0);
                continue;
            }
            changed = 1;
        }
        if (Sound_StepLinearRamp(&player->volume)) {
            changed = 1;
        }
        if (changed) {
            func_0204003c(&player->stream, data_02067604[player->unkbd] +
                                             (data_02067604[player->fade.current >> 8] +
                                              data_02067604[player->volume.current >> 8]));
        }
        if (Sound_StepLinearRamp(&player->pan)) {
            value = player->pan.current >> 8;
            if (player->header->channelCount == 2) {
                if (value >= 64) {
                    value = (value - 64) << 1;
                    NNS_SndStrmSetChannelPan(&player->stream, 0, value);
                    NNS_SndStrmSetChannelPan(&player->stream, 1, 127);
                } else {
                    NNS_SndStrmSetChannelPan(&player->stream, 0, 0);
                    NNS_SndStrmSetChannelPan(&player->stream, 1, value << 1);
                }
            } else {
                NNS_SndStrmSetChannelPan(&player->stream, 0, value);
            }
        }
    }
}
