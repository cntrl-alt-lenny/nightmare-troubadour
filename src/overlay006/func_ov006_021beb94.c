typedef unsigned int u32;

typedef struct {
    char pad0[0xc];
    int unkc;
} UnkStruct;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

int func_ov006_021beb94(UnkStruct *self, int show) {
    self->unkc = show;
    if (self->unkc) {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0x8) << 8);
    } else {
        u32 planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0x8) << 8);
    }
    return 1;
}
