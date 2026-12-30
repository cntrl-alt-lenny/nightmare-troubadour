extern int *data_ov000_022643bc[];

extern void func_ov000_021c14d0(int row, int column);

int func_ov000_021c1d80(int arg0, int arg1) {
    int row = arg0 + 10;
    int column = arg1 - 1;

    func_ov000_021c14d0(row + 1, column + 1);
    return data_ov000_022643bc[row][column];
}
