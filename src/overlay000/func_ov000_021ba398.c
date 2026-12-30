extern unsigned int func_ov000_021bacec(int index);
extern void func_02000db4(void);
extern int func_ov000_021ba414(int, int, int, int, int, int, int, unsigned int, unsigned int, int, void (*)(void));

int func_ov000_021ba398(int a, int b, int index, int c, int d, int e, int f)
{
    unsigned int first = func_ov000_021bacec(index);

    return func_ov000_021ba414(a, b, c, d, e, f, 1, first, func_ov000_021bacec(2), 0x40, func_02000db4);
}
