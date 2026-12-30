/* Defined as void so far, but its result (that of func_02012efc) is used here. */
extern int func_02012e08(void);
extern void func_ov000_021bdc94(int, int);

int func_ov000_021c0640(int *args) {
    if (args[2] == -1) {
        func_ov000_021bdc94(args[1], func_02012e08());
    } else {
        func_ov000_021bdc94(args[1], args[2]);
    }
    return 1;
}
