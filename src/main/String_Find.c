int String_GetLength(const char *s);

/* Position of the pattern in the text, or -1. */
int String_Find(const char *text, const char *pattern) {
    int length = String_GetLength(pattern);
    int size = String_GetLength(text);
    int i;

    for (i = 0; i < size - length + 1; i++) {
        if (pattern[0] == text[i]) {
            int j;
            int different = 0;
            for (j = 0; j < length; j++) {
                if (text[i + j] != pattern[j]) {
                    different = 1;
                    break;
                }
            }
            if (different == 0) {
                return i;
            }
        }
    }
    return -1;
}
