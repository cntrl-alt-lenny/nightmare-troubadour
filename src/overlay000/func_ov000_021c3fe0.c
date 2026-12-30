extern int data_ov000_02258320[];
extern int *data_ov000_022582e0[];
extern void func_ov000_021c36e0(int row, int column);

int func_ov000_021c3fe0(int row, int column) {
    func_ov000_021c36e0(row, column);
    if (column > 100) {
        return data_ov000_02258320[column - 101];
    }
    return data_ov000_022582e0[row - 1][column - 1];
}
