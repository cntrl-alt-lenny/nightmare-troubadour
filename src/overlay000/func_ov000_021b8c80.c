typedef unsigned int u32;

typedef struct {
    int unk0;
    u32 unk4_0 : 1;
    u32 unk4_1 : 2;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Unk;

void func_ov000_021b8c80(Unk *obj, u32 value) {
    obj->unk4_0 = value;
}
