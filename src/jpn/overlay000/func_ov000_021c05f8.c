/* Defined as void so far, but its result (that of func_02012efc) is used here. */
extern int func_02012e08(void);
extern void func_ov000_021bdd08(int, int, int);

int func_ov000_021c05f8(int *args) {
    if (args[3] == -1) {
        func_ov000_021bdd08(args[1], args[2], func_02012e08());
    } else {
        func_ov000_021bdd08(args[1], args[2], args[3]);
    }
    return 1;
}
