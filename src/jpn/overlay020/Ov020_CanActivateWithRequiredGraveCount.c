#include "../game/ov020_player_fields.h"
#include "../game/ov020_duel.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

int Ov020_CanActivateWithRequiredGraveCount(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int threshold = 1;

    switch (effect->id) {
    case BLASTING_THE_RUINS:
        threshold = 30;
        break;
    case REVERSAL_OF_GRAVES:
        threshold = 15;
        break;
    }
    unsigned graveCount = gOv020_Duel_GraveCount[effect->player & 1].value;
    return graveCount >= (unsigned)threshold;
}
