extern int func_ov015_022763ac(void);
extern void func_ov015_02276390(int *x, int *y);
extern void func_02018c10(int, int, int);

int func_ov000_021c0164(void) {
    int x;
    int y;

    if (func_ov015_022763ac()) {
        return 0;
    }
    func_ov015_02276390(&x, &y);
    func_02018c10(0, x, y);
    return 1;
}
