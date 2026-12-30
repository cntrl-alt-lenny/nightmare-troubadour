#include "../game/sound_commands.h"

void SND_SetMasterPan(int pan) {
    PushCommand_impl(24, pan, 0, 0, 0);
}
