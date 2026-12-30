typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;

void func_0204e8c8(Node *node, Node *list) {
    Node *prev = node->prev;
    Node *next = node->next;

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
