typedef struct DestructorNode {
    struct DestructorNode *next;
    void (*dtor)(void *obj);
    void *obj;
} DestructorNode;

extern DestructorNode *data_021b4264;

void func_0205fbdc(void *obj, void (*dtor)(void *obj), DestructorNode *node) {
    node->next = data_021b4264;
    node->dtor = dtor;
    node->obj = obj;
    data_021b4264 = node;
}
