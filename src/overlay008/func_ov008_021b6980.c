typedef unsigned int u32;

typedef struct {
    char pad0[0x14];
    int unk14;
} Unk021beb4c;

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

int func_ov008_021b6980(Unk021beb4c *arg0, int show) {
    arg0->unk14 = show;
    if (arg0->unk14) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes | 0x1) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes & ~0x1) << 8);
    }
    return 1;
}
