extern int *data_ov000_0225a198[];
extern int *data_ov000_0225a0f0[];
extern void func_ov000_021c36e4(void);

int func_ov000_021c402c(int row, int column) {
    func_ov000_021c36e4();
    if (column >= 100) {
        return data_ov000_0225a0f0[row - 1][column - 101];
    }
    return data_ov000_0225a198[row - 1][column - 1];
}
