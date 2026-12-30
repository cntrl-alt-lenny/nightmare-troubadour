#include "game/card_ids.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_card_search.h"

int Ov020_CanActivateJudgementOfPharaoh(Ov020Effect *self, Ov020Effect *unusedContext) {
    if (Ov020_CountInGraveByExactId(self->player, FRIENDSHIP) != 0) return 1;
    return Ov020_CountInGraveByExactId(self->player, UNITY) != 0;
}
