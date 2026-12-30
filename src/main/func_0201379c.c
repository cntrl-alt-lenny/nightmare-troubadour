extern int func_02018640(int arg0);
extern int func_02018ce0(void);
extern int func_02019a70(int id, int index);
extern int func_ov000_021c402c(int row, int column);

int func_0201379c(int row, int offset) {
    int level = func_02018640(row);
    int index = func_02018ce0();
    int step;

    if (index <= 2) {
        step = 0;
    } else {
        step = index - 2;
    }
    if (func_02019a70(row, index)) {
        return func_ov000_021c402c(row, offset + (step * 3 + 0x65));
    }
    return func_ov000_021c402c(row, offset + ((level >= 5 ? 1 : 0) + ((level - 1) * 3 + 2)));
}
