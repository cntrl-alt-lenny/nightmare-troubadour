#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_02235130(int id);

int Ov020_AiRepliesWithSolomonsLawbook(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int slot;

    if (data_ov020_0227fc6c.turnPlayer == effect->player) {
        return 0;
    }
    for (slot = 0; slot <= 10; slot++) {
        if (Ov020_GetSlot(effect->player, slot)->card.id != 0) {
            if (((Ov020_GetSlot(effect->player, slot)->flags >> 5) & 1) == 0) {
                if (func_ov020_02235130(Ov020_GetSlot(effect->player, slot)->card.id) > 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
