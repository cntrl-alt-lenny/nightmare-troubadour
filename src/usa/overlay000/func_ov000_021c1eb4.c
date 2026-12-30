extern int data_ov000_0226779c[];
extern int *data_ov000_02261a68[];
extern void func_ov000_021c15cc(int row, int column);

int func_ov000_021c1eb4(int row, int column) {
    func_ov000_021c15cc(row, column);
    if (column > 100) {
        return data_ov000_0226779c[column - 101];
    }
    return data_ov000_02261a68[row - 1][column - 1];
}
