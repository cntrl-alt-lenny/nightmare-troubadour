extern int wctomb(char *out, int value);
extern unsigned char *func_02058250(unsigned char *dst, const unsigned char *src, unsigned int n);

unsigned int func_02054b6c(char *dst, const unsigned short *src, unsigned int size) {
    unsigned int used = 0;
    char *out;
    int count;
    char buf[4];

    if (dst == 0 || src == 0) {
        return 0;
    }
    out = buf;
    do {
        if (*src == 0) {
            dst[used] = 0;
            break;
        }
        count = wctomb(out, *src++);
        if (used + count > size) {
            break;
        }
        func_02058250((unsigned char *)dst + used, (unsigned char *)out, count);
        used += count;
    } while (used <= size);
    return used;
}
