#include "../game/sound_commands.h"

void SND_SetChannelVolume(int channels, int volume, int volumeHigh) {
    PushCommand_impl(20, channels, volume, volumeHigh, 0);
}
