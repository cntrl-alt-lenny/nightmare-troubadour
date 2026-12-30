#include "../game/sound_capture.h"
#include "../game/sound_commands.h"

void NNS_SndWaveOutSetPan(WaveChannel *self, int arg) {
    if (self->active == 0) {
        return;
    }
    SND_SetChannelPan(1 << self->channel, arg);
}
