typedef struct Object Object;

struct Object {
    char pad0[0xb8];
    void (*unkB8)(Object *);
};

typedef struct {
    int unk0;
    Object unk4;
} Owner;

extern int func_ov000_021bb1ec(Object *obj);

int func_ov000_021bb0d0(Owner *owner) {
    return func_ov000_021bb1ec(&owner->unk4);
}
