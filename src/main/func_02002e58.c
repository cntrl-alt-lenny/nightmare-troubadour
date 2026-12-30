typedef struct {
    int unk0;
} TextState;

extern char *data_02093dc8[9][2];
extern int data_02093dc0;

extern void func_02004ba8(void *glyph, int x, int y, int size, int colour, int width, void *tiles, int rowBytes);

void func_02002e58(TextState *text, int code, void *tiles, int x, int y, int size) {
    int glyphBytes;
    int rowBytes;
    char *base = 0;

    switch (size) {
    case 8:
        glyphBytes = 32;
        base = data_02093dc8[0][0] + 0x80;
        rowBytes = 4;
        break;
    case 10:
        glyphBytes = 50;
        base = data_02093dc8[1][0] + 0x80;
        rowBytes = 5;
        break;
    case 12:
        glyphBytes = 72;
        base = data_02093dc8[2][0] + 0x80;
        rowBytes = 6;
        break;
    case 14:
        glyphBytes = 98;
        base = data_02093dc8[3][0] + 0x80;
        rowBytes = 7;
        break;
    case 16:
        glyphBytes = 128;
        base = data_02093dc8[4][0] + 0x80;
        rowBytes = 8;
        break;
    }
    if (base == 0) {
        return;
    }
    base += glyphBytes * code;
    func_02004ba8(base, x, y, size, data_02093dc0, text->unk0, tiles, rowBytes);
}
