unsigned char *strcat(unsigned char *dst, const unsigned char *src) {
    unsigned char *p = dst;

    while (*p++) {
    }
    p--;
    while ((*p++ = *src++) != 0) {
    }
    return dst;
}
