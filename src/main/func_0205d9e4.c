int func_0205d9e4(unsigned int value) {
    int count;
    unsigned char *p;

    if (value != 0) {
        p = (unsigned char *)&value;
        count = 0;
        while (*p == 0) {
            count += 8;
            p++;
        }
        *p = ~*p;
        while (*p & 1) {
            count++;
            *p >>= 1;
        }
        return count;
    }
    return 32;
}
