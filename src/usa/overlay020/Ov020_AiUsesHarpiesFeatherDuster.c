#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesHarpiesFeatherDuster(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountSpellsAndTraps(1 - effect->player) > 1;
}
