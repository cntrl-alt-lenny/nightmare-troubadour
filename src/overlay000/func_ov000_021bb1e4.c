typedef struct Object Object;

struct Object {
    char pad0[0xb8];
    void (*unkB8)(Object *);
};

void func_ov000_021bb1e4(Object *obj, void (*callback)(Object *)) {
    obj->unkB8 = callback;
}
