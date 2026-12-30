#include "../game/ov020_ai.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_prediction.h"

int Ov020_AiUsesMysticBox(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_AiCompareBoards(effect->player) > 0) {
        return 0;
    }
    return Ov020_CountMonsters(effect->player) > 1;
}
