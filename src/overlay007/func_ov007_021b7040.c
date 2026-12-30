typedef unsigned int u32;

typedef struct {
    char pad0[0x20];
    u32 unk20;
} UnkStruct;

int func_ov007_021b7040(UnkStruct *self) {
    self->unk20 = self->unk20 * 0x343fd + 0x269ec3;
    return (self->unk20 >> 16) & 0x7fff;
}
