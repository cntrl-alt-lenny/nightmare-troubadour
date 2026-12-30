#include "../game/sound_entry.h"
extern short data_021a9d58;

int func_0202d0f8(void) {
    SoundEntry *entry;

    if (data_021a9d58 >= 0) {
        entry = data_021a9d9c[data_021a9d58];
        if (entry != 0) {
            return entry->id & 0xffff;
        }
    }
    return -1;
}
