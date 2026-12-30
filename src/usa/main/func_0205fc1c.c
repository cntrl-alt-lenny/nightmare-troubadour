typedef struct DestructorNode {
    struct DestructorNode *next;
    void (*dtor)(void *obj);
    void *obj;
} DestructorNode;

extern DestructorNode *data_021b4364;

void func_0205fc1c(void *obj, void (*dtor)(void *obj), DestructorNode *node) {
    node->next = data_021b4364;
    node->dtor = dtor;
    node->obj = obj;
    data_021b4364 = node;
}
