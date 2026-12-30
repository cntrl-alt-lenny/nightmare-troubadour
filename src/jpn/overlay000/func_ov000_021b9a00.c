extern int func_ov000_021ba6b8(int arg0, int card);
extern int func_ov000_021b9a20(int arg0, int arg1);

int func_ov000_021b9a00(int arg0, int card) {
    return func_ov000_021b9a20(arg0, func_ov000_021ba6b8(arg0, card));
}
