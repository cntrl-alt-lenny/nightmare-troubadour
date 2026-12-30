#include "game/card_ids.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effects.h"
#include "../game/ov020_queue.h"

/* For each Life Absorbing Machine node with parameter 0, request a gain of half the
 * node's value for the effect's player. Bad Reaction to Simochi can turn it into damage. */
int Ov020_QueueHalfLifePointCostRefund(Ov020Node *node, void *context) {
    /* Nested tests keep the original branches. */
    if (node->effectId == LIFE_ABSORBING_MACHINE) {
        if (node->parameter == 0) {
            Ov020_QueueGainLifePoints(((Ov020Effect *)context)->player, (u32)node->value >> 1);
        }
    }
    return 0;
}
