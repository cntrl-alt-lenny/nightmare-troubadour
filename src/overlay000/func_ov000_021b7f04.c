typedef unsigned int u32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define WINDOWS_MASK 0xe000

void func_ov000_021b7f04(int screen, int mode) {
    switch (screen) {
    case 0:
        REG_DISPCNT = (REG_DISPCNT & ~WINDOWS_MASK) | (mode << 13);
        return;
    case 1:
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | (mode << 13);
        return;
    default:
        return;
    }
}
