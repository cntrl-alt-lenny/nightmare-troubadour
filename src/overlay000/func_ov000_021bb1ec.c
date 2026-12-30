typedef struct Object Object;

struct Object {
    char pad0[0xb8];
    void (*unkB8)(Object *);
};

/* Its definition is written as void (void), but the result is tested here. */
extern int func_ov000_021bb6c0(Object *obj);
extern void func_ov000_021ba118(Object *obj);

int func_ov000_021bb1ec(Object *obj) {
    if (func_ov000_021bb6c0(obj)) {
        if (obj->unkB8) {
            obj->unkB8(obj);
        }
        func_ov000_021ba118(obj);
    }
    return 0;
}
