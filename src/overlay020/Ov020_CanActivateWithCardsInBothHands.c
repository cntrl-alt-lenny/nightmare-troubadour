#include "game/ov020_duel.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_effect_steps.h"

int Ov020_CanActivateWithCardsInBothHands(Ov020Effect *effect) {
    int handCount = (int)gOv020_Duel.players[(1 - effect->player) & 1].handCount;

    if (handCount != 0) {
        if (Ov020_CountHandExceptSource(effect, effect->player) > 0) {
            return 1;
        }
    }
    return 0;
}
