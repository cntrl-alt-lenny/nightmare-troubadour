#include "game/sound.h"

int func_02032e6c(SoundStreamPlayer *player, AdpcmState *out, int key, int channel) {
    int i;
    AdpcmSlot *slot = player->state->slots;

    for (i = 0; i < 8; i++, slot++) {
        if (slot->key == key && slot->adpcm.channel == channel) {
            out->sample = slot->adpcm.sample;
            out->index = slot->adpcm.index;
            out->channel = channel;
            return 1;
        }
    }
    return 0;
}
