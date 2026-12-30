#include "game/list_node.h"

int List_Unlink(ListNode *node) {
    ListNode *prev = node->prev;
    ListNode *next = node->next;

    if (prev) {
        prev->next = next;
    }
    if (next) {
        next->prev = prev;
    }
    return 0;
}
