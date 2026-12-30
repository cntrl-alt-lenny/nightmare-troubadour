#include "game/types.h"
#include "../game/library_objects.h"

int func_02035024(G3dAnmObj **list, G3dAnmObj *node) {
    G3dAnmObj *cur;
    G3dAnmObj *prev = *list;

    if (prev == 0) {
        return 0;
    }
    if (prev == node) {
        *list = prev->next;
        node->next = 0;
        return 1;
    }
    for (cur = prev->next; cur != 0; cur = cur->next) {
        if (cur == node) {
            prev->next = cur->next;
            cur->next = 0;
            return 1;
        }
        prev = cur;
    }
    return 0;
}
