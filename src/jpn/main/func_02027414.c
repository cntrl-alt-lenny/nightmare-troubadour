typedef unsigned short u16;
typedef unsigned int u32;

/* Two symbols two bytes apart: the columns of one table of u16 pairs. */
extern u16 data_020624ac[][2];
extern u16 data_020624ae[][2];

int func_02027414(int id) {
    u32 i;

    for (i = 0; i < 0x50; i++) {
        if (id == data_020624ac[i][0]) {
            return data_020624ae[i][0];
        }
    }
    return 3;
}
