extern int func_ov015_0227858c(void);
extern void func_ov015_02278570(int *x, int *y);
extern void func_02018c58(int, int, int);

int func_ov000_021c0260(void) {
    int x;
    int y;

    if (func_ov015_0227858c()) {
        return 0;
    }
    func_ov015_02278570(&x, &y);
    func_02018c58(0, x, y);
    return 1;
}
