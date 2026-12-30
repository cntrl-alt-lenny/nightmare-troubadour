#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

int func_ov020_0224ae78(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int slot;

    if (data_ov020_0227f9cc.phase == 5) {
        for (slot = 5; slot <= 10; slot++) {
            if (Ov020_GetSlot(1 - effect->player, slot)->card.id != 0) {
                if (((Ov020_GetSlot(1 - effect->player, slot)->flags >> 19) & 1) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
