#include "../game/ov020_player_fields.h"
#include "game/ov020_choice_ids.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation_summon.h"
#include "../game/ov020_request.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartOptionalSummonFromHand(Ov020Effect *effect, Ov020Effect *previous) {
    int side = effect->player ^ effect->swapPlayer;
    unsigned int i;

    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return -1;
    }
    i = 0;
    if (i < gOv020_HandCounts[side & 1].value) {
        do {
            if (Ov020_CountListableCards(side, effect->id, i) != 0) {
                return Ov020_StartOptionalActivation(effect, previous);
            }
            i++;
        } while (i < gOv020_Duel.players[side & 1].handCount);
    }
    switch (EFFECTS.startState) {
    case 0:
        Ov020_ShowPrompt(side, MSG_NO_SUMMON);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov020_RequestCardPrompt(1 - side, EFFECT_KEY_DECLINED);
        return -1;
    }
    return -1;
}
