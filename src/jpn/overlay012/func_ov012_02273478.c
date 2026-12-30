typedef unsigned char u8;

typedef struct {
    u8 unk0[2][8];
} Table_0225e840;

extern const Table_0225e840 data_ov012_02273660;

u8 func_ov012_02273478(int row, int column) {
    Table_0225e840 table = data_ov012_02273660;

    return table.unk0[row][column];
}
