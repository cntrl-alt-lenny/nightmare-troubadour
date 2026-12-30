typedef unsigned char u8;

extern u8 data_02095689[];

int func_020273ac(void) {
    int i;
    u8 *p = data_02095689;
    int total = 0;

    for (i = 1; i < 0x434; i++) {
        total += (u8)(p[0x704] & 0xf);
        p++;
    }
    return total;
}
