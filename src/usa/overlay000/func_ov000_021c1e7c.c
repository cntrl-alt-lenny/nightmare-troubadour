extern int *data_ov000_02261a68[];

extern void func_ov000_021c15cc(int row, int column);

int func_ov000_021c1e7c(int arg0, int arg1) {
    int row = arg0 + 10;
    int column = arg1 - 1;

    func_ov000_021c15cc(row + 1, column + 1);
    return data_ov000_02261a68[row][column];
}
