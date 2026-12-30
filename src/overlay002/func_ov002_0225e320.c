typedef unsigned short u16;

extern void func_020062a8(int);
extern void func_020074b8(void);

int func_ov002_0225e320(void)
{
    *(volatile u16 *)0x04000304 &= ~0x8000;
    func_020062a8(1);
    func_020062a8(2);
    func_020074b8();
    return 1;
}
