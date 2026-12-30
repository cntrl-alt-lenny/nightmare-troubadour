#include "game/card_ids.h"
#include "../game/ov020_field.h"
#include "../game/ov020_costs.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_slot_stats.h"

/* The card is not prohibited, and the player can pay 500 Life Points for each Chain Energy with
 * some left. */
int Ov020_PassesCardBanAndLifePointChecks(int player, int cardId) {
    if (Ov020_IsCardProhibited(cardId, -1) != 0) {
        return 0;
    }
    return DUEL.players[player & 1].lifePoints > Ov020_CountActiveCards(CHAIN_ENERGY) * 500;
}
