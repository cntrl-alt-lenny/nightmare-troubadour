#include "game/sound_entry.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern CategoryVolume data_021ab7a4[];
extern CategoryScale data_021ab7b0[];
extern int Div(int num, int denom);

int func_0202d28c(SoundEntry *entry) {
    int category = 0;
    int volume;

    if (entry->id & 0x1000000) {
        category = 1;
        if (entry->id & 0x2000000) {
            category = 2;
        }
    }
    if (entry->unkc.unk1d == 0) {
        return 0;
    }
    volume = Div(entry->unkc.unk1b * entry->unkc.unk1c, 127);
    volume = Div(volume * (data_021ab7a4[category].unk0 >> 8), 127);
    return Div(volume * data_021ab7b0[category].unk0, 127);
}
