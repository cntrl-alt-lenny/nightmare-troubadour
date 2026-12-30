typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern void func_020062a8(int);
extern void func_020074b8(void);
extern void VBlank_ClearCallback(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);

int func_ov015_0225e328(void)
{
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    *(volatile u32 *)0x04001000 &= ~0xe000;
    VBlank_ClearCallback();
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x3f, -16);
    return 1;
}
