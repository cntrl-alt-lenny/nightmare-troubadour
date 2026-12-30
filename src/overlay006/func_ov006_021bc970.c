typedef unsigned int u32;

typedef struct {
    char pad0[0x48];
    int unk48;
} Unk021beb4c;

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

int func_ov006_021bc970(Unk021beb4c *arg0, int show) {
    arg0->unk48 = show;
    if (arg0->unk48) {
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
