typedef struct {
    unsigned short first : 6;
    unsigned short pad : 2;
    unsigned short second : 6;
} WindowMasks;

extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);

int func_020261f4(void) {
    GXx_SetMasterBrightness_((unsigned short *)0x0400006c, 0);
    GXx_SetMasterBrightness_((unsigned short *)0x0400106c, 0);
    *(volatile unsigned int *)0x4000000 &= ~0xe000;
    *(volatile unsigned int *)0x4001000 &= ~0xe000;
    ((volatile WindowMasks *)0x4000048)->first = 0x20;
    ((volatile WindowMasks *)0x4000048)->second = 0x20;
    ((volatile WindowMasks *)0x400004a)->first = 0x20;
    ((volatile WindowMasks *)0x4001048)->first = 0x20;
    ((volatile WindowMasks *)0x4001048)->second = 0x20;
    ((volatile WindowMasks *)0x400104a)->first = 0x20;
    *(volatile unsigned short *)0x4000050 = 0;
    *(volatile unsigned short *)0x4001050 = 0;
    return 1;
}
