#include "game/ov020_field.h"
#include "game/ov020_ai.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_prediction.h"

int Ov020_AiRepliesWithTheRegulationOfTribe(Ov020Effect *effect) {
    if (DUEL.turnPlayer == 1 - effect->player && DUEL.phase == 0) {
        if (Ov020_AiCompareBoards(effect->player) <= 0) {
            if (Ov020_CountMonstersWithFilters(1 - effect->player, 1, 1)) {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
