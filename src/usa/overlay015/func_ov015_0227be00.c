typedef unsigned char u8;

typedef struct {
    u8 unk0[2][9];
} Table_02269d20;

extern const Table_02269d20 data_ov015_02280bc0;

u8 func_ov015_0227be00(int row, int column) {
    Table_02269d20 table = data_ov015_02280bc0;

    return table.unk0[row][column];
}
