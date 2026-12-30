char *strcpy(char *dst, const char *src) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    unsigned int align = (unsigned int)s & 3;
    unsigned int word;

    if (((unsigned int)d & 3) == align) {
        if (align != 0) {
            if ((*d = *s) == 0) {
                return dst;
            }
            for (align = 3 - align; align != 0; --align) {
                if ((*++d = *++s) == 0) {
                    return dst;
                }
            }
            ++d;
            ++s;
        }
        word = *(const unsigned int *)s;
        if (((word + 0xfefefeff) & 0x80808080) == 0) {
            d -= 4;
            do {
                *(unsigned int *)(d += 4) = word;
                word = *(const unsigned int *)(s += 4);
            } while (((word + 0xfefefeff) & 0x80808080) == 0);
            d += 4;
        }
    }
    if ((*d = *s) == 0) {
        return dst;
    }
    do {
    } while ((*++d = *++s) != 0);
    return dst;
}
