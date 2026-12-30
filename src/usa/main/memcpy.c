void *memcpy(void *dst, const void *src, unsigned int count) {
    unsigned char *d = dst;
    const unsigned char *s = src;

    if (count == 0) {
        return dst;
    }
    do {
        *d++ = *s++;
    } while (--count != 0);
    return dst;
}
