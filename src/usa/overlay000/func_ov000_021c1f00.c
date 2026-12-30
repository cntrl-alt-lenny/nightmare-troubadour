extern int *data_ov000_0226fc40[];
extern int *data_ov000_0226fce8[];
extern void func_ov000_021c15d0(void);

int func_ov000_021c1f00(int row, int column) {
    func_ov000_021c15d0();
    if (column >= 100) {
        return data_ov000_0226fce8[row - 1][column - 101];
    }
    return data_ov000_0226fc40[row - 1][column - 1];
}
