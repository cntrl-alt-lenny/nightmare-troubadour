typedef struct {
    char pad0[0x24];
    int unk24;
} Ov000Unk;

int func_ov000_021b77b8(Ov000Unk *obj) {
    return obj->unk24 != -1;
}
