#include <nitro/fs_queue.h>
void func_0204dc3c(FsQueueLink *node, FsQueueLink *list) {
    FsQueueLink *prev = node->prev;
    FsQueueLink *next = node->next;

    if (prev != 0) {
        prev->next = next;
    }
    if (next != 0) {
        next->prev = prev;
    }
    while (list->next != 0) {
        list = list->next;
    }
    list->next = node;
    node->prev = list;
    node->next = 0;
}
