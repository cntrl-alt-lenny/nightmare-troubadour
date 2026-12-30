#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern Ov020_02280274 data_ov020_02280274;

int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test) {
    int count = 0;
    int player;
    int slot;

    data_ov020_02280274.unk4bc = 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            if (test(effect, player, slot) != 0) {
                count++;
            }
        }
    }
    return count;
}
