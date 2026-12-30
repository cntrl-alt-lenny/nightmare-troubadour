typedef unsigned int u32;

typedef struct {
    char pad0[0x164];
    int unk164;
} Unk021b6fdc;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

int func_ov007_021b6fdc(Unk021b6fdc *arg0, int show) {
    arg0->unk164 = show;
    if (arg0->unk164) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DISPCNT & ~0x1f00;

        REG_DISPCNT = rest | ((planes | 0x8) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DISPCNT & ~0x1f00;

        REG_DISPCNT = rest | ((planes & ~0x8) << 8);
    }
    return 1;
}
