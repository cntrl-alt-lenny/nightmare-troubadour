#include "game/sound_entry.h"

int func_0202d81c(void) {
    SoundEntry *entry = data_021ab8f4;
    int i;

    for (i = 0; i < 26; i++, entry++) {
        if (entry->unk4e >= 0 && (entry->unk4c & 0x11) == 0) {
            return 1;
        }
    }
    return 0;
}
