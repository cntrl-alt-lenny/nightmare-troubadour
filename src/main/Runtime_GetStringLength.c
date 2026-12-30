int Runtime_GetStringLength(const unsigned char *s) {
    int n = -1;

    do {
        n++;
    } while (*s++);
    return n;
}
