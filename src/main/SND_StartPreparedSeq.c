#include "game/sound_commands.h"

void SND_StartPreparedSeq(int player) {
    PushCommand_impl(3, player, 0, 0, 0);
}
