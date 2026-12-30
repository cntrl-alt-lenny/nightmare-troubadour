#include "../game/sound_commands.h"

void SND_StopSeq(int player) {
    PushCommand_impl(1, player, 0, 0, 0);
}
