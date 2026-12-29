#include "game/ov020_ai.h"
#include "game/ov020_field_counts.h"

int Ov020_AiRepliesWithCurseOfFiend(Ov020Effect *effect) {
    return Ov020_CountMonsters(effect->player) == 0;
}
