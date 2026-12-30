#include <nitro/fs_queue.h>
void func_0204dc44(FsQueueLink *link) {
    FsQueueLink *prev = link->prev;
    FsQueueLink *next = link->next;

    if (prev != 0) {
        prev->next = next;
    }
    if (next != 0) {
        next->prev = prev;
    }
    link->prev = 0;
    link->next = link->prev;
}
