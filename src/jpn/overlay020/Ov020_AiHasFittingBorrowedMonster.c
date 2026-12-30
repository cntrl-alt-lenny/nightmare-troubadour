#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_AiHasFittingBorrowedMonster(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    for (i = 0; i <= 4; i++) {
        if (Ov020_GetSlot(effect->player, i)->card.id != 0) {
            int player = effect->player;

            if (player != Ov020_GetSlot(player, i)->card.player) {
                if (Ov020_EffectFitsSlot(effect, player, i) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
