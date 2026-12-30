#include "../game/sound_commands.h"

void SND_InvalidateSeqData(int start, int end) {
    PushCommand_impl(30, start, end, 0, 0);
}
