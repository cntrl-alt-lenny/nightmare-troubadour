typedef unsigned short u16;

#define REG_POWCNT1 (*(volatile u16 *)0x04000304)

extern void func_020062a8(int);
extern void func_020074b8(void);

int func_ov002_0225e320(void)
{
    REG_POWCNT1 &= ~0x8000;
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    return 1;
}
