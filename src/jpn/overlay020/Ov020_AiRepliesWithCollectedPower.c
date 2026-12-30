#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021bdc08(int player, int slot, int cardId);

int Ov020_AiRepliesWithCollectedPower(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    if (Ov020_CountFittingSlotsOf(effect, effect->player) == 0) {
        return 0;
    }
    for (i = 5; i < 10; i++) {
        if (Ov020_GetSlot(1 - effect->player, i)->card.id != 0 &&
            Ov020_GetSlot(1 - effect->player, i)->faceUp != 0) {
            if (func_ov020_021bdc08(1 - effect->player, i,
                                    Ov020_GetSlot(1 - effect->player, i)->card.id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
