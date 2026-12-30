extern int func_02018438(int arg0);
extern int func_02018ad8(void);
extern int func_02019868(int id, int index);
extern int func_ov000_021c1e04(int row, int column);

int func_02013594(int row, int offset) {
    int level = func_02018438(row);
    int index = func_02018ad8();
    int step;

    if (index <= 2) {
        step = 0;
    } else {
        step = index - 2;
    }
    if (func_02019868(row, index)) {
        return func_ov000_021c1e04(row, offset + (step * 3 + 0x65));
    }
    return func_ov000_021c1e04(row, offset + ((level >= 5 ? 1 : 0) + ((level - 1) * 3 + 2)));
}
