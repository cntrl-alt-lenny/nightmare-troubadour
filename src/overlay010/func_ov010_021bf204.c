typedef unsigned int u32;

typedef struct {
    char pad0[0x78];
    int unk78;
} UnkStruct;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

int func_ov010_021bf204(UnkStruct *self, int show) {
    self->unk78 = show;
    if (self->unk78) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0xc) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0xc) << 8);
    }
    return 1;
}
