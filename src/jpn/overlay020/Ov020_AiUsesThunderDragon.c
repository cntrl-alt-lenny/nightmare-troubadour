#include "../game/ov020_ai.h"
#include "../game/ov020_card_search.h"

int Ov020_AiUsesThunderDragon(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountInDeck(effect->player, effect->id);
}
