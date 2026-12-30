#include "game/sound_load.h"
extern SoundReadSlot data_021ac2bc[];

SoundReadSlot *func_020315ec(SoundBlock *block) {
    int count;
    SoundReadSlot *slot = data_021ac2bc;
    int i;
    int used;

    if (((block->unk10 >> 20) & 0xf) == 0xc) {
        slot += 8;
        count = 2;
    } else {
        count = 8;
        if (block->unk1b != 2) {
            used = 0;
            for (i = count; i > 0; i--) {
                if (slot->unk4 != 0 && slot->unk20 != 2) {
                    used++;
                }
                slot++;
            }
            if (used >= 2) {
                return 0;
            }
            slot = data_021ac2bc;
        }
    }
    do {
        if (slot->unk4 == 0) {
            return slot;
        }
        slot++;
        count--;
    } while (count > 0);
    return 0;
}
