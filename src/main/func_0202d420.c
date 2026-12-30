#include "game/sound_entry.h"
extern short data_021ab714;

int func_0202d420(void) {
    SoundEntry *entry;

    if (data_021ab714 >= 0) {
        entry = data_021ab760[data_021ab714];
        if (entry != 0) {
            return entry->id & 0xffff;
        }
    }
    return -1;
}
