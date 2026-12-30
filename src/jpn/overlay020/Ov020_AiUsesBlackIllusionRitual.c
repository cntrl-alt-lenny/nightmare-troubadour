#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

/* Shared by Tribe-Infecting Virus, Black Illusion Ritual. */
int Ov020_AiUsesBlackIllusionRitual(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
