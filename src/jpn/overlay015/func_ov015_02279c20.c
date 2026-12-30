typedef unsigned char u8;

typedef struct {
    u8 unk0[2][9];
} Table_02269d20;

extern const Table_02269d20 data_ov015_0227e980;

u8 func_ov015_02279c20(int row, int column) {
    Table_02269d20 table = data_ov015_0227e980;

    return table.unk0[row][column];
}
