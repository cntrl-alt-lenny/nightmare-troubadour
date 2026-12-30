extern int func_02018480(int arg0);
extern int func_02018b20(void);
extern int func_020198b0(int id, int index);
extern int func_ov000_021c1f00(int row, int column);

int func_020135dc(int row, int offset) {
    int level = func_02018480(row);
    int index = func_02018b20();
    int step;

    if (index <= 2) {
        step = 0;
    } else {
        step = index - 2;
    }
    if (func_020198b0(row, index)) {
        return func_ov000_021c1f00(row, offset + (step * 3 + 0x65));
    }
    return func_ov000_021c1f00(row, offset + ((level >= 5 ? 1 : 0) + ((level - 1) * 3 + 2)));
}
