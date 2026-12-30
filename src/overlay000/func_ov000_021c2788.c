/* Defined as void so far, but its result (that of func_02013104) is used here. */
extern int func_02013010(void);
extern void func_ov000_021bfeb0(int, int, int);

int func_ov000_021c2788(int *args) {
    if (args[3] == -1) {
        func_ov000_021bfeb0(args[1], args[2], func_02013010());
    } else {
        func_ov000_021bfeb0(args[1], args[2], args[3]);
    }
    return 1;
}
