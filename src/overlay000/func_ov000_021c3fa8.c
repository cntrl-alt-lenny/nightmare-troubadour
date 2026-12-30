extern int *data_ov000_022582e0[];

/* Defined without parameters, but this caller sets up two arguments. */
extern void func_ov000_021c36e0(int row, int column);

int func_ov000_021c3fa8(int arg0, int arg1) {
    int row = arg0 + 10;
    int column = arg1 - 1;

    func_ov000_021c36e0(row + 1, column + 1);
    return data_ov000_022582e0[row][column];
}
