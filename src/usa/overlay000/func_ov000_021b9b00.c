extern int func_ov000_021ba7b8(int arg0, int card);
extern int func_ov000_021b9b20(int arg0, int arg1);

int func_ov000_021b9b00(int arg0, int card) {
    return func_ov000_021b9b20(arg0, func_ov000_021ba7b8(arg0, card));
}
