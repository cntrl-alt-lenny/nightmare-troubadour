/* Defined as void so far, but its result (that of func_02012f44) is used here. */
extern int func_02012e50(void);
extern void func_ov000_021bde04(int, int, int);

int func_ov000_021c06f4(int *args) {
    if (args[3] == -1) {
        func_ov000_021bde04(args[1], args[2], func_02012e50());
    } else {
        func_ov000_021bde04(args[1], args[2], args[3]);
    }
    return 1;
}
