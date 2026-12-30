#include "../game/library_objects.h"

void NNS_FndInitList(void *list, unsigned short linkOffset) {
    FndList *p = list;

    p->head = 0;
    p->tail = 0;
    p->count = 0;
    p->linkOffset = linkOffset;
}
