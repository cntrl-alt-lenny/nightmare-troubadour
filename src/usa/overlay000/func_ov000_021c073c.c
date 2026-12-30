/* Defined as void so far, but its result (that of func_02012f44) is used here. */
extern int func_02012e50(void);
extern void func_ov000_021bdd90(int, int);

int func_ov000_021c073c(int *args) {
    if (args[2] == -1) {
        func_ov000_021bdd90(args[1], func_02012e50());
    } else {
        func_ov000_021bdd90(args[1], args[2]);
    }
    return 1;
}
