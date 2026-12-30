typedef struct DestructorNode {
    struct DestructorNode *next;
    void (*dtor)(void *obj);
    void *obj;
} DestructorNode;

extern DestructorNode *data_021b6404;

void func_02060908(void *obj, void (*dtor)(void *obj), DestructorNode *node) {
    node->next = data_021b6404;
    node->dtor = dtor;
    node->obj = obj;
    data_021b6404 = node;
}
