extern void func_02002a3c(void);
extern int func_02001ec0(int a, int b, int c, int d, int e, int f, void (*callback)(void));

int func_020012b8(int a, int b, int c, int d, int e, int f) {
    return func_02001ec0(a, b, c, d, e, f, func_02002a3c);
}
