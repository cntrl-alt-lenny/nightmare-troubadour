#include "game/sound.h"
typedef unsigned short u16;

void Sound_ResetStreamBlockFill(SoundStreamCursor *cursor) {
    cursor->filled = 0;
    cursor->channels[0].filled = cursor->channels[1].filled = 0;
}
