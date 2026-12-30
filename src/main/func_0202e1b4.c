#include "game/sound_entry.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

int func_0202e1b4(u32 id, int number) {
    SoundEntry *entry = &data_021ab8f4[number];
    int priority;
    int entryPriority;

    if (entry->unk4e < 0) {
        return 1;
    }
    priority = data_021ab734[id & 0xffff].unk0 & 0x7f;
    entryPriority = data_021ab734[entry->id & 0xffff].unk0 & 0x7f;
    return priority >= entryPriority;
}
