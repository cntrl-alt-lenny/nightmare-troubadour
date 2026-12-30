#include "../game/sound_commands.h"

void SNDi_SetPlayerParam(int player, int param, int value, int commandArg) {
    PushCommand_impl(6, player, param, value, commandArg);
}
