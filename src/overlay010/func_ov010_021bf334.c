typedef struct {
    char pad0[0x14];
    int unk14;
    char pad18[0x58];
    int unk70;
} UnkOv010_021bf334;

int func_ov010_021bf334(UnkOv010_021bf334 *self, int value) {
    self->unk14 = value;
    self->unk70 = value >= 0 && value < 0x1f;
    return 1;
}
