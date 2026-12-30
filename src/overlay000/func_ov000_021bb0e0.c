typedef struct Object Object;

typedef struct {
    short unk0, unk2;
    int unk4, unk8, unkC, unk10;
} Unk94;

typedef struct {
    char pad0[0xdc];
} Sprite;

typedef struct {
    Object *unk0;
    Sprite unk4;
    unsigned int unkE0_0 : 8;
    unsigned int unkE0_8 : 16;
    unsigned int unkE0_24 : 8;
} Owner;

extern void func_ov000_021baf78(Object *obj, int index);
extern unsigned int func_ov000_021bafdc(Object *obj, int index);
extern void func_ov000_021bad70(Object *obj, int index, Unk94 *dst);
extern void func_ov000_021bb5e4(Sprite *obj, Unk94 *src);
extern int func_ov000_021bb228(Sprite *obj);

int func_ov000_021bb0e0(Owner *owner) {
    Unk94 frameData;
    Object *obj = owner->unk0;
    int index = owner->unkE0_0;
    unsigned int frame;

    func_ov000_021baf78(obj, index);
    frame = func_ov000_021bafdc(obj, index);
    if (frame != owner->unkE0_8) {
        func_ov000_021bad70(obj, index, &frameData);
        func_ov000_021bb5e4(&owner->unk4, &frameData);
        owner->unkE0_8 = frame;
    }
    return func_ov000_021bb228(&owner->unk4);
}
