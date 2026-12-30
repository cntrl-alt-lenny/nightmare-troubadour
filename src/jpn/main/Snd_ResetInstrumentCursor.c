#include "../game/sound_commands.h"

SndInstCursor Snd_ResetInstrumentCursor(const SndBank *bank) {
    SndInstCursor start;

    start.instNo = 0;
    start.subNo = 0;
    return start;
}
