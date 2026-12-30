#include "../game/ov020_field.h"
#include "../game/ov020_effects.h"

Ov020Node *Ov020_FindNodeWhereFromSlot(
        Ov020Slot *slot, int (*test)(Ov020Node *, void *), void *context) {
    unsigned short index = slot->chain;
    Ov020Node *node;

    while (index != 0) {
        node = &data_ov020_0227fb74[index];
        index = node->next;
        if (test(node, context)) {
            return node;
        }
    }
    return 0;
}
