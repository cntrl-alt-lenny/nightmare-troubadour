#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation_summon.h"

int Ov020_CanActivateSummonFromHandList(Ov020Effect *effect, Ov020Effect *context) {
    int player = effect->player ^ effect->swapPlayer;
    unsigned int i;

    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    i = 0;
    if (i < gOv020_HandCounts[player & 1].value) {
        do {
            if (Ov020_CountListableCards(player, effect->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].handCount);
    }
    return 0;
}
