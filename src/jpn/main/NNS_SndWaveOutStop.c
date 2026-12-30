#include "../game/sound_capture.h"
#include "../game/sound_commands.h"

void NNS_SndWaveOutStop(WaveChannel *self) {
    if (self->active == 0) {
        return;
    }
    SND_StopTimer(1 << self->channel, 0, 0, 0);
    self->active = 0;
}
