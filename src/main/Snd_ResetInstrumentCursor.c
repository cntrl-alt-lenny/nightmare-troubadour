#include "game/sound_commands.h"

void Snd_ResetInstrumentCursor(SndInstCursor *cursor, SndBank *unusedBank) {
    SndInstCursor start;

    start.instNo = 0;
    start.subNo = 0;
    *cursor = start;
}
