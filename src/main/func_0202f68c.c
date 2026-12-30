#include "game/sound_entry.h"

extern unsigned short data_021ab710;
extern unsigned short data_021ab704;

/* The argument is either a number or the address of an entry that holds one. */
unsigned int func_0202f68c(unsigned int id) {
    unsigned int kind;

    if (id & 0x8000000) {
        return id;
    }
    if (id > 0xffff) {
        return ((SoundEntry *)id)->id;
    }
    kind = data_021ab734[id].unk1 & 0xf;
    if (id < data_021ab710 && id >= data_021ab704) {
        id |= 0x1000000;
        if (data_021ab734[id].unk7 & 0x80) {
            id |= 0x2000000;
        }
    }
    return id | 0x8000000 | (kind << 20);
}
