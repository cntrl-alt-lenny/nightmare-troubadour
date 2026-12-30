#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_slot_stats.h"

int Ov020_FitsSlotBlindDestruction(Ov020Effect *self, int player, int idx) {
    int n;
    if (idx >= 5)
        return 0;
    if (Ov020_GetSlot(player, idx)->card.id == 0)
        return 0;
    if (Ov020_GetSlot(player, idx)->faceUp == 0)
        return 0;
    if (self->targets[0] != 0) {
        n = func_ov020_021c4ba4(player, idx);
        if (n > 6)
            n = 6;
        return self->targets[0] == n;
    }
    return 1;
}
