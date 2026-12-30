#include "../game/sound_commands.h"

void SND_ResetMasterPan(void) {
    PushCommand_impl(24, -1, 0, 0, 0);
}
