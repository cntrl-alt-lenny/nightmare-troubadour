#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateWithAnyMonsterInHand(Ov020Effect *effect, Ov020Effect *unusedContext) {
    u32 i;

    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            if (Card_IsMonster(DUEL.players[effect->player & 1].hand[i].id) != 0) {
                return 1;
            }
            i++;
        } while (i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 0;
}
