typedef unsigned short u16;
typedef unsigned int u32;

/* Two symbols two bytes apart: the columns of one table of u16 pairs. */
extern u16 data_020631d8[][2];
extern u16 data_020631da[][2];

int func_02027604(int id) {
    u32 i;

    for (i = 0; i < 0x50; i++) {
        if (id == data_020631d8[i][0]) {
            return data_020631da[i][0];
        }
    }
    return 3;
}
