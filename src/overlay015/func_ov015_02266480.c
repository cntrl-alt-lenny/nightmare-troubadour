typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern void func_020062a8(int);
extern void func_020074b8(void);
extern void VBlank_ClearCallback(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);

int func_ov015_02266480(void) {
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    *(volatile u32 *)0x4000018 = 0;
    VBlank_ClearCallback();
    G2x_SetPlaneBrightness((volatile u16 *)0x4000050, 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x4001050, 0x3f, -16);
    GXx_SetMasterBrightness_((unsigned short *)0x400006c, 0);
    GXx_SetMasterBrightness_((unsigned short *)0x400106c, 0);
    return 1;
}
