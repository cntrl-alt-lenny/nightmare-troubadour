typedef unsigned short u16;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} UnkStruct;

int func_ov003_021b8e4c(UnkStruct *self) {
    int b = self->unkC * 31 / 255;
    int g = self->unk8 * 31 / 255;
    int r = self->unk4 * 31 / 255;

    *(u16 *)0x05000400 = ((r >> 12) & 0x1f) | ((u16)(((b >> 12) & 0x1f) << 10) | (((g >> 12) & 0x1f) << 5));
    *(u16 *)0x05000000 = *(u16 *)0x05000400;
    return 1;
}
