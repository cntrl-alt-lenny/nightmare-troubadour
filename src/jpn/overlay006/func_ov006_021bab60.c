#include "../game/ov006_shared.h"

void *func_ov006_021bab60(Ov006_021bb7dc *self, void *record, int id) {
    Ov006_021bd748 *node = record;
    Ov006_021bd748 *found;

    if (node->id == id) {
        return node;
    }
    if (node->child != 0) {
        found = func_ov006_021bab60(self, node->child, id);
        if (found != 0) {
            return found;
        }
    }
    if (node->next != 0) {
        found = func_ov006_021bab60(self, node->next, id);
        if (found != 0) {
            return found;
        }
    }
    return 0;
}
