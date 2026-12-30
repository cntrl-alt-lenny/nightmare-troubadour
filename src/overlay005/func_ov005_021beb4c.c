typedef unsigned int u32;

typedef struct {
    char pad0[0xac];
    int unkac;
} Unk021beb4c;

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

int func_ov005_021beb4c(Unk021beb4c *arg0, int show) {
    arg0->unkac = show;
    if (arg0->unkac) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes | 0xc) << 8);
    } else {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        u32 rest = REG_DB_DISPCNT & ~0x1f00;

        REG_DB_DISPCNT = rest | ((planes & ~0xc) << 8);
    }
    return 1;
}
