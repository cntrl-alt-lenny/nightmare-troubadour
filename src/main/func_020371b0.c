typedef struct Node {
    char pad0[0x10];
    struct Node *next;
} Node;

int func_020371b0(Node **list, Node *node) {
    Node *cur;
    Node *prev = *list;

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
