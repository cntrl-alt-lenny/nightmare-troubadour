typedef unsigned short u16;
typedef unsigned int u32;

/* Two symbols two bytes apart: the columns of one table of u16 pairs. */
extern u16 data_020624ec[][2];
extern u16 data_020624ee[][2];

int func_0202745c(int id) {
    u32 i;

    for (i = 0; i < 0x50; i++) {
        if (id == data_020624ec[i][0]) {
            return data_020624ee[i][0];
        }
    }
    return 3;
}
