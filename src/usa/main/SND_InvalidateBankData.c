#include "../game/sound_commands.h"

void SND_InvalidateBankData(int start, int end) {
    PushCommand_impl(31, start, end, 0, 0);
}
