#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesGroundCollapse(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountFreeMonsterZones(1 - effect->player) >= 2;
}
