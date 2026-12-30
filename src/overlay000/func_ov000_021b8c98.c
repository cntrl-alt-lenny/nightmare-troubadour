typedef struct {
    int unk0;
    unsigned int unk4_0 : 1;
    unsigned int unk4_1 : 2;
    unsigned int unk4_3 : 29;
} Ov000Unk;

void func_ov000_021b8c98(Ov000Unk *obj, unsigned int value) {
    obj->unk4_1 = value;
}
