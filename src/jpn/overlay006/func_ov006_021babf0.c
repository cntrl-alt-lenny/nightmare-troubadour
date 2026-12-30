#include "../game/ov006_shared.h"

int func_ov006_021babf0(void *self, Ov006_021bd748 *node, Ov006_021bd748 *added, int depth) {
    if (depth == 0) {
        if (node->child == 0) {
            node->child = added;
            added->parent = node;
            return 1;
        }
        func_ov006_021babf0(self, node->child, added, depth + 1);
    } else {
        if (node->next == 0) {
            added->prev = node;
            added->parent = added->prev->parent;
            node->next = added;
            return 1;
        }
        func_ov006_021babf0(self, node->next, added, depth + 1);
    }
    return 1;
}
