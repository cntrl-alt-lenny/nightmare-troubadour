#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"

int Ov020_FitsSlotOtherMonster(Ov020Effect *self, int player, int idx) {
    if (idx > 4) return 0;
    if (Ov020_GetSlot(player, idx)->card.id == 0)
        return 0;
    return self->copy != Ov020_GetSlot(player, idx)->card.player + (Ov020_GetSlot(player, idx)->card.index << 1);
}
