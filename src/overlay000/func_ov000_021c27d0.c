/* Defined as void so far, but its result (that of func_02013104) is used here. */
extern int func_02013010(void);
extern void func_ov000_021bfe3c(int, int);

int func_ov000_021c27d0(int *args) {
    if (args[2] == -1) {
        func_ov000_021bfe3c(args[1], func_02013010());
    } else {
        func_ov000_021bfe3c(args[1], args[2]);
    }
    return 1;
}
