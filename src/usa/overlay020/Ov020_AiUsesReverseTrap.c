#include "../game/ov020_ai.h"
#include "../game/ov020_prediction.h"

int Ov020_AiUsesReverseTrap(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int score;
    int useCard;

    if (effect->slot >= FIELD_SLOT) {
        return 0;
    }
    if (Ov020_AiCompareBoards(effect->player) > 0) {
        return 0;
    }
    Ov020_GetSlot(effect->player, effect->slot)->faceUp = 1;
    score = Ov020_AiCompareBoards(effect->player);
    Ov020_GetSlot(effect->player, effect->slot)->faceUp = 0;
    useCard = 0;
    if (score > 0) {
        useCard = 1;
    }
    return useCard;
}
