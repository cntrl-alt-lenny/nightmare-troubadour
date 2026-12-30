int func_02055918(unsigned short *out, const unsigned char *src, unsigned int length) {
    if (src == 0) {
        return 0;
    }
    if (length == 0) {
        return -1;
    }
    if (out != 0) {
        *out = *src;
    }
    if (*src == 0) {
        return 0;
    }
    return 1;
}
