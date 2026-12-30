typedef unsigned int u32;

typedef struct {
    char pad0[0x1f8];
    u32 unk1f8;
} UnkStruct;

u32 func_ov005_021bb7a8(UnkStruct *self) {
    self->unk1f8 = self->unk1f8 * 0x343fd + 0x269ec3;
    return (self->unk1f8 >> 16) & 0x7fff;
}
