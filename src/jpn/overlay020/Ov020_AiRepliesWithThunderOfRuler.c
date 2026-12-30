#include "../game/ov020_ai.h"
#include "../game/ov020_prediction.h"
#include "../game/ov020_slot_effects.h"

int Ov020_AiRepliesWithThunderOfRuler(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_SlotHasEffect(1 - effect->player, PLAYER_EFFECTS, effect->id) != 0) {
        return 0;
    }
    return Ov020_AiCompareBoards(effect->player) < 0;
}
