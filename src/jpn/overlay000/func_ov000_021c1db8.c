extern int data_ov000_02269700[];
extern int *data_ov000_022643bc[];
extern void func_ov000_021c14d0(int row, int column);

int func_ov000_021c1db8(int row, int column) {
    func_ov000_021c14d0(row, column);
    if (column > 100) {
        return data_ov000_02269700[column - 101];
    }
    return data_ov000_022643bc[row - 1][column - 1];
}
