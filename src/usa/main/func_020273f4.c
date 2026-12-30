typedef unsigned char u8;

extern u8 data_020956e9[];

int func_020273f4(void) {
    int i;
    u8 *p = data_020956e9;
    int total = 0;

    for (i = 1; i < 0x434; i++) {
        total += (u8)(p[0x704] & 0xf);
        p++;
    }
    return total;
}
