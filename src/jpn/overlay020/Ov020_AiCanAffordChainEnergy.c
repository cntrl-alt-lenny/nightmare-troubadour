#include "game/card_ids.h"
#include "../game/ov020_field.h"
#include "../game/ov020_ai_event.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiCanAffordChainEnergy(int player) {
    int cost = Ov020_CountActiveCards(CHAIN_ENERGY) * 500;
    int lifePoints = DUEL.players[player & 1].lifePoints;

    return lifePoints > cost;
}
