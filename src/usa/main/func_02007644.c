extern unsigned char data_02096238[];

/* No return value for other ids: the original leaves r0 as it is. */
unsigned char *func_02007644(int id) {
    unsigned char *p = data_02096238;

    switch (id) {
    case 1:
        return &p[1];
    case 3:
        return &p[0];
    case 8:
        return &p[2];
    }
}
