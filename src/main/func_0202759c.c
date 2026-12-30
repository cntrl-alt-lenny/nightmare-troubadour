typedef unsigned char u8;

extern u8 data_02096fa9[];

int func_0202759c(void) {
    int i;
    u8 *p = data_02096fa9;
    int total = 0;

    for (i = 1; i < 0x434; i++) {
        total += (u8)(p[0x704] & 0xf);
        p++;
    }
    return total;
}
