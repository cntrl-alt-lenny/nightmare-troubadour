typedef unsigned int u32;

typedef struct {
    char pad0[0x70];
    int unk70;
} UnkStruct;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

int func_ov005_021bfcd8(UnkStruct *self, int show) {
    self->unk70 = show;
    if (self->unk70) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0xc) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0xc) << 8);
    }
    return 1;
}
