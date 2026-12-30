#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation_summon.h"

/* After the opponent's Normal or Flip Summon: needs a hand card that can be listed. */
int Ov020_CanActivateHiddenSoldier(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;

    if (effect->event == EVENT_NORMAL_SUMMON || effect->event == EVENT_FLIP_SUMMON) {
        if (effect->detail.summon.player == effect->player) {
            return 0;
        }
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        i = 0;
        if (i < gOv020_HandCounts[effect->player & 1].value) {
            do {
                if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                    return 1;
                }
                i++;
            } while (i < gOv020_Duel.players[effect->player & 1].handCount);
        }
    }
    return 0;
}
