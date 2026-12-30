extern int func_ov015_0226159c(void);
extern void func_ov015_02261580(int *x, int *y);
extern void func_02018e18(int, int, int);

int func_ov000_021c22f4(void) {
    int x;
    int y;

    if (func_ov015_0226159c()) {
        return 0;
    }
    func_ov015_02261580(&x, &y);
    func_02018e18(0, x, y);
    return 1;
}
