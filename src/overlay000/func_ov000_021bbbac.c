extern int func_ov000_021bc864(int arg0, int card);
extern int func_ov000_021bbbcc(int arg0, int arg1);

int func_ov000_021bbbac(int arg0, int card) {
    return func_ov000_021bbbcc(arg0, func_ov000_021bc864(arg0, card));
}
