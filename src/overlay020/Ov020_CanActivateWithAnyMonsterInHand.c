#include "game/ov020_field.h"
#include "game/ov020_effect_steps.h"
#include "game/card_text.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateWithAnyMonsterInHand(Ov020Effect *effect, Ov020Effect *unusedContext) {
    u32 i;

    for (i = 0; i < DUEL.players[effect->player & 1].handCount; i++) {
        if (Card_IsMonster(DUEL.players[effect->player & 1].hand[i].id) != 0) {
            return 1;
        }
    }
    return 0;
}
