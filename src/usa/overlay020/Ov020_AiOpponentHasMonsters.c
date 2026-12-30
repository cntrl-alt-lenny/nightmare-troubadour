#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiOpponentHasMonsters(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountMonsters(1 - effect->player) > 0;
}
