#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_piles.h"

int func_ov020_021f8ea4(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->choiceCount != 0) {
        int index = Ov020_FindInGrave(effect->player, effect->targets[effect->choiceCount - 1]);

        if (index >= 0) {
            Ov020_ReturnGraveCardToHandOrExtra(effect, effect->player,
                    &gOv020_Duel.players[effect->player & 1].grave[index]);
        }
        effect->choiceCount--;
        return 0x80;
    }
    return 0;
}
