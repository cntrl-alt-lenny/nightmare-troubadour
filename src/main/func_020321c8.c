#include "game/sound.h"
#include "game/library_objects.h"
extern signed char data_021acfc0[];
extern const unsigned char data_020633e4[];
extern int func_0204033c(SndStrm *stream, int count, const unsigned char *channels);

int func_020321c8(SoundStreamPlayer *player) {
    unsigned int j;
    int i;
    signed char *used;
    const unsigned char *order;
    unsigned int channel;

    player->channels[0] = player->channels[1] = 0xff;
    used = data_021acfc0;
    for (i = player->channelCount - 1; i >= 0; i--) {
        for (j = 0, order = data_020633e4; j < 16; j++, order++) {
            channel = *order;
            if (used[channel] == 0) {
                used[channel] = 1;
                player->channels[i] = channel;
                break;
            }
        }
    }
    return func_0204033c(&player->stream, player->channelCount, player->channels) != 0;
}
