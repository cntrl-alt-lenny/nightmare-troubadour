typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u32 *)0x4000000)

int func_ov004_021bd2c4(int unused) {
    u32 windows;
    u32 planes;

    windows = (REG_DISPCNT & 0xe000) >> 13;
    REG_DISPCNT = (REG_DISPCNT & ~0xe000) | ((windows & ~1) << 13);
    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~8) << 8);
    return 1;
}
