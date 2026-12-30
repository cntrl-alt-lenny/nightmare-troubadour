extern int *data_ov000_0226ec40[];
extern int *data_ov000_0226ece8[];
extern void func_ov000_021c14d4(void);

int func_ov000_021c1e04(int row, int column) {
    func_ov000_021c14d4();
    if (column >= 100) {
        return data_ov000_0226ece8[row - 1][column - 101];
    }
    return data_ov000_0226ec40[row - 1][column - 1];
}
