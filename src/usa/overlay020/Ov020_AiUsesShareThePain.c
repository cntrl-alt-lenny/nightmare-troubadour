#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesShareThePain(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int n = Ov020_CountMonsters(1 - effect->player);

    return n < Ov020_CountMonsters(effect->player);
}
