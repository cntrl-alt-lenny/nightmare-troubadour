#include "game/ov020_field.h"
#include "game/ov020_duel.h"
#include "game/ov020_battle.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_slot_stats.h"

/* A zero destroyNext spares the first matching active equip. */
void Ov020_DestroyMatchingEquips(unsigned player, int slot, int cardId, int destroyNext) {
    unsigned index;
    Ov020Node *node;
    int sourcePlayer, sourceSlot;

    index = Ov020_GetSlot(player, slot)->chain;
    if (index == 0) {
        return;
    }
    do {
        node = &DUEL.nodes[index];
        index = node->next;
        if (node->kind == 10) {
            sourcePlayer = node->source & 0xff;
            sourceSlot = (node->source >> 8) & 0xff;
            if (Ov020_IsCardActiveAt(sourcePlayer, sourceSlot, cardId) != 0) {
                if (destroyNext != 0) {
                    Ov020_DestroySlotBySourceId(sourcePlayer, sourceSlot, 0, 0);
                } else {
                    destroyNext = 1;
                }
            }
        }
    } while (index != 0);
}
