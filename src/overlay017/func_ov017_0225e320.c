typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_02026f24(void);
extern void func_02026db4(void);
extern void func_020062a8(int);
extern void func_020074b8(void);

int func_ov017_0225e320(void)
{
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x3f, -16);
    func_02026f24();
    func_02026db4();
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    *(volatile u32 *)0x04000018 = 0;
    return 1;
}
