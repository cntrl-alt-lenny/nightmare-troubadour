#include "../game/sound_entry.h"
extern short data_021a9e58;

int func_0202d138(void) {
    SoundEntry *entry;

    if (data_021a9e58 >= 0) {
        entry = data_021a9e9c[data_021a9e58];
        if (entry != 0) {
            return entry->id & 0xffff;
        }
    }
    return -1;
}
