unsigned char *func_02058250(unsigned char *dst, const unsigned char *src, unsigned int n) {
    unsigned char *p = dst;

    while (n != 0) {
        if ((*p++ = *src++) == 0) {
            while (--n != 0) {
                *p++ = 0;
            }
            return dst;
        }
        n--;
    }
    return dst;
}
