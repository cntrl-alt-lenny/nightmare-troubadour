extern unsigned char data_02097af8[];

/* No return value for other ids: the original leaves r0 as it is. */
unsigned char *func_02007720(int id) {
    unsigned char *p = data_02097af8;

    switch (id) {
    case 1:
        return &p[1];
    case 3:
        return &p[0];
    case 8:
        return &p[2];
    }
}
