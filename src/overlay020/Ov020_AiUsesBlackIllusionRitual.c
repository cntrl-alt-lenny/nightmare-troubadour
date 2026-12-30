#include "game/ov020_ai.h"
#include "game/ov020_field_counts.h"

int Ov020_AiUsesBlackIllusionRitual(Ov020Effect *effect) {
    return Ov020_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
