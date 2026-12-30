#include "game/ov020_effect_cards.h"
#include "game/ov020_effect.h"
#include "game/ov020_card_search.h"

int Ov020_CanActivateJudgmentOfPharaoh(Ov020Effect *self) {
    if (Ov020_CountInGraveByExactId(self->player, YU_JO_FRIENDSHIP) != 0) return 1;
    return Ov020_CountInGraveByExactId(self->player, UNITY) != 0;
}
