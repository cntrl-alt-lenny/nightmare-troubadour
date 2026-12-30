#include "game/ov020_effects.h"
#include "game/card_ids.h"
#include "game/ov020_costs.h"
#include "game/ov020_display_commands.h"
#include "game/ov020_field_counts.h"
#include "game/ov020_queue.h"

void Ov020_PayChainEnergyCost(int player) {
    int i;
    int activeCopies;

    activeCopies = Ov020_CountActiveCards(CHAIN_ENERGY);
    if (activeCopies <= 0) {
        return;
    }
    Ov020_QueueShowActiveCardEffects(-1, CHAIN_ENERGY);
    for (i = 0; i < activeCopies; i++) {
        Ov020_QueueLoseLifePointsAsCost(player, 500);
    }
}
