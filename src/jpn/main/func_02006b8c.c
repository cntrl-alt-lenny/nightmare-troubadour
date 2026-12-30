extern int func_02006c3c(const char *str);

int func_02006b8c(const char *str, const char *pattern) {
    int len = func_02006c3c(pattern);
    int length = func_02006c3c(str);
    int i, j;

    for (i = 0; i < length - len + 1; i++) {
        if (pattern[0] == str[i]) {
            int mismatch = 0;
            for (j = 0; j < len; j++) {
                if (str[i + j] != pattern[j]) {
                    mismatch = 1;
                    break;
                }
            }
            if (!mismatch) {
                return i;
            }
        }
    }
    return -1;
}
