#include "../game/power.h"

void PMi_PrependList(PmCallback **head, PmCallback *new_node) {
    if (head != 0) {
        new_node->next = *head;
        *head = new_node;
    }
}
