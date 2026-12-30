typedef struct {
    int unk0;
    unsigned int unk4_0 : 1;
    unsigned int unk4_1 : 2;
    unsigned int unk4_3 : 29;
} Ov000Unk;

unsigned int func_ov000_021b8cb0(Ov000Unk *obj) {
    return obj->unk4_1;
}
