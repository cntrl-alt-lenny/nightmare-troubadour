typedef struct {
    const char *cursor;
    int atEnd;
} StringSource;

extern int func_02057d18(void *context, int ch, int action);
extern int func_02057d90(int (*read)(void *, int, int), void *context, const char *format, char *args);

int vsscanf(const char *src, const char *format, char *args) {
    StringSource in;

    in.cursor = src;
    if (src == 0 || *(const unsigned char *)src == 0) {
        return -1;
    }
    in.atEnd = 0;
    return func_02057d90(func_02057d18, &in, format, args);
}
