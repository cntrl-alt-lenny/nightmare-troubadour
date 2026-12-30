typedef struct Node {
    struct Node *parent;
    struct Node *child;
    struct Node *prev;
    struct Node *next;
} Node;

int func_ov006_021bcf20(void *self, Node *node, Node *added, int depth) {
    if (depth == 0) {
        if (node->child == 0) {
            node->child = added;
            added->parent = node;
            return 1;
        }
        func_ov006_021bcf20(self, node->child, added, depth + 1);
    } else {
        if (node->next == 0) {
            added->prev = node;
            added->parent = added->prev->parent;
            node->next = added;
            return 1;
        }
        func_ov006_021bcf20(self, node->next, added, depth + 1);
    }
    return 1;
}
