typedef struct {
    const unsigned char *cursor;
    int atEnd;
} StringSource;

int func_02056fec(void *context, int ch, int action) {
    StringSource *source = (StringSource *)context;

    switch (action) {
    case 0: {
        unsigned char next = *source->cursor;

        if (next == 0) {
            source->atEnd = 1;
            return -1;
        }
        source->cursor++;
        return next;
    }
    case 1:
        if (source->atEnd == 0) {
            source->cursor--;
        } else {
            source->atEnd = 0;
        }
        return ch;
    case 2:
        return source->atEnd;
    default:
        return 0;
    }
}
