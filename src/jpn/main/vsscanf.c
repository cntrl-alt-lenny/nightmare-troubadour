typedef struct {
    const char *cursor;
    int atEnd;
} StringSource;

extern int func_02056fec(void *context, int ch, int action);
extern int func_02057064(int (*read)(void *, int, int), void *context, const char *format, char *args);

int vsscanf(const char *src, const char *format, char *args) {
    StringSource in;

    in.cursor = src;
    if (src == 0 || *(const unsigned char *)src == 0) {
        return -1;
    }
    in.atEnd = 0;
    return func_02057064(func_02056fec, &in, format, args);
}
