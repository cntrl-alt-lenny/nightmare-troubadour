#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_field_counts.h"

/* The player needs a monster, and every other card in hand must be the player's own. */
int Ov020_CanActivateMonsterRecovery(Ov020Effect *effect, Ov020Effect *unusedContext) {
    u32 i;

    if (Ov020_CountMonsters(effect->player) == 0) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[effect->player & 1].value) {
        do {
            if (effect->copy != COPY(DUEL.players[effect->player & 1].hand[i])) {
                if (effect->player !=
                    ((Ov020CardWord *)Ov020_GetCardWord(effect->player, HAND, i))->player) {
                    return 0;
                }
            }
            i++;
        } while (i < gOv020_Duel.players[effect->player & 1].handCount);
    }
    return 1;
}
