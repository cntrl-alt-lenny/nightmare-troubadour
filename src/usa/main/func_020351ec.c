#include "../game/library_objects.h"
typedef unsigned char u8;

void func_020351ec(G3dAnmObj **list, G3dAnmObj *obj) {
    G3dAnmObj *cur;
    G3dAnmObj *next;
    G3dAnmObj *last;

    cur = *list;
    if (cur == 0) {
        *list = obj;
        return;
    }
    next = cur->next;
    if (next == 0) {
        if (cur->priority > obj->priority) {
            last = obj;
            while (last->next != 0) {
                last = last->next;
            }
            last->next = cur;
            *list = obj;
        } else {
            cur->next = obj;
        }
        return;
    }
    while (next != 0) {
        if (next->priority >= obj->priority) {
            last = obj;
            while (last->next != 0) {
                last = last->next;
            }
            cur->next = obj;
            last->next = next;
            return;
        }
        cur = next;
        next = next->next;
    }
    cur->next = obj;
}
