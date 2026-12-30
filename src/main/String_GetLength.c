int String_GetLength(const char *s) {
    int n = 0;

    while (*s++ != 0) {
        n++;
    }
    return n;
}
