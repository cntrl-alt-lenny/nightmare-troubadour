typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int unk0;
} TextState;

extern char *data_02093dc8[9][2];
extern int data_02093dc0;

extern void func_02002e58(TextState *text, int code, void *tiles, int x, int y, int size);
extern void func_02004ba8(void *glyph, int x, int y, int size, int colour, int width, void *tiles, int rowBytes);

static inline int GetLevel1Index(u8 lead, u8 trail) {
    return (lead - 0x88 - (lead >= 0xe0 ? 0x40 : 0)) * 188 + (trail + 0x170) - (trail >> 7);
}

static inline int GetSymbolIndex(u8 lead, u8 trail) {
    return (lead - 0x81) * 188 + (trail - 0x40) - (trail >> 7);
}

void func_02002cb8(TextState *text, int code, void *tiles, int x, int y, int size) {
    int glyphBytes;
    int rowBytes;
    char *base;
    int index;

    if (code < 0x80) {
        func_02002e58(text, code, tiles, x, y, size);
        return;
    }
    base = 0;
    if (code >= 0x889f) {
        index = GetLevel1Index(((u16)code >> 8) & 0xff, code & 0xff);
    } else {
        index = GetSymbolIndex(((u16)code >> 8) & 0xff, code & 0xff);
    }
    switch (size) {
    case 8:
        glyphBytes = 32;
        base = data_02093dc8[0][1];
        rowBytes = 4;
        break;
    case 10:
        glyphBytes = 50;
        base = data_02093dc8[1][1];
        rowBytes = 5;
        break;
    case 12:
        glyphBytes = 72;
        base = data_02093dc8[2][1];
        rowBytes = 6;
        break;
    case 14:
        glyphBytes = 98;
        base = data_02093dc8[3][1];
        rowBytes = 7;
        break;
    case 16:
        glyphBytes = 128;
        base = data_02093dc8[4][1];
        rowBytes = 8;
        break;
    }
    if (base == 0) {
        return;
    }
    base += glyphBytes * index;
    func_02004ba8(base, x, y, size, data_02093dc0, text->unk0, tiles, rowBytes);
}
