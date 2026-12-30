#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"

int Ov020_FitsSlotDesertSunlight(Ov020Effect *self, int player, int idx) {
    if (player != self->player) return 0;
    if (idx >= 5) return 0;
    if (Ov020_GetSlot(player, idx)->card.id == 0) return 0;
    if (Ov020_GetSlot(player, idx)->faceUp != 0) {
        if (Ov020_GetSlot(player, idx)->battlePosition != 0) return 0;
    }
    return 1;
}
