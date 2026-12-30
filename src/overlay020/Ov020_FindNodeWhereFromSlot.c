#include "game/ov020_field.h"
#include "game/ov020_effects.h"

Ov020Node *Ov020_FindNodeWhereFromSlot(
        Ov020Slot *slot, int (*test)(Ov020Node *, void *), void *context) {
    unsigned short index = slot->chain;
    Ov020Node *node;

    if (index == 0) {
        goto ret0;
    }
    do {
        node = &DUEL.nodes[index];
        index = node->next;
        if (test(node, context)) {
            return node;
        }
    } while (index != 0);
ret0:
    return 0;
}
