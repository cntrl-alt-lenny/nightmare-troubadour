#include "../game/sound_commands.h"

void SND_LockChannel(int channels, int commandArg) {
    PushCommand_impl(26, channels, commandArg, 0, 0);
}
