extern void func_02002a3c(void);
extern int Text_LayoutMixedWidth(int a, int b, int c, int d, int e, int f, void (*callback)(void));

int func_020012ec(int a, int b, int c, int d, int e, int f) {
    return Text_LayoutMixedWidth(a, b, c, d, e, f, func_02002a3c);
}
