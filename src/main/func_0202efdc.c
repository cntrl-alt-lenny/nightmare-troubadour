#include "game/sound_entry.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern void func_0202e33c(SoundEntry *entry, int frames);

int func_0202efdc(SoundEntry *self, u32 id) {
    u32 i;
    int result;
    SoundEntry *entry = data_021ab8f4;

    if (id == 0) {
        id = self->id;
    }
    result = 0;
    for (i = 0; i < 26; i++, entry++) {
        if (entry->unk4e >= 0 && entry->id == id && (entry->unk4c & 0x4000)
                && (entry->id & 0x1000000) && entry != self) {
            result = 1;
            if (id == 0) {
                func_0202e33c(entry, 0);
            }
        }
    }
    return result;
}
