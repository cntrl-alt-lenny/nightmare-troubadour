#include "game/sound_entry.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern unsigned int func_0202f68c(unsigned int id);

/* The argument is either a sound id or already the address of an entry. */
SoundEntry *func_0202d3b4(u32 id) {
    SoundEntry *entry = data_021ab8f4;
    int i;

    if (id > 0xffff && (id & 0x8000000) == 0) {
        return (SoundEntry *)id;
    }
    id = func_0202f68c(id);
    for (i = 0; i < 26; i++, entry++) {
        if (entry->unk4e >= 0 && entry->id == id) {
            return entry;
        }
    }
    return 0;
}
