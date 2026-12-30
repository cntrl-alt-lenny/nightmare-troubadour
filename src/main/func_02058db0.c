char *func_02058db0(const char *s, int c) {
    const unsigned char *p = (const unsigned char *)s;
    unsigned int ch = c & 0xff;
    unsigned int cur;

    while ((cur = *p++) != 0) {
        if (cur == ch) {
            return (char *)(p - 1);
        }
    }
    return ch != 0 ? 0 : (char *)(p - 1);
}
