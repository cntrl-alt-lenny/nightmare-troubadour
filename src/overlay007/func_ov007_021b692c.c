typedef unsigned int u32;

typedef struct {
    char pad0[0xc];
    int unkc;
} Unk021b692c;

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

int func_ov007_021b692c(Unk021b692c *arg0, int show) {
    arg0->unkc = show;
    if (arg0->unkc) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes | 0x8) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes & ~0x8) << 8);
    }
    return 1;
}
