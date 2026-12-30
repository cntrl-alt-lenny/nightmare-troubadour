int Runtime_GetStringLength(const char *string) {
    const unsigned char *s = (const unsigned char *)string;
    int n = -1;

    do {
        n++;
    } while (*s++);
    return n;
}
