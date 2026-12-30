typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int unk0;
} TextState;

typedef struct {
    int halfWidth;
} TextSettings;

extern TextSettings gTextSettings;
extern char *data_02093dc8[9][2];

extern void func_020052d8(void *glyph, int x, int y, int size, int width, void *tiles, int rowBytes);

static inline int GetLevel1Index(u8 lead, u8 trail) {
    return (lead - 0x88 - (lead >= 0xe0 ? 0x40 : 0)) * 188 + (trail + 0x170) - (trail >> 7);
}

static inline int GetSymbolIndex(u8 lead, u8 trail) {
    return (lead - 0x81) * 188 + (trail - 0x40) - (trail >> 7);
}

void func_02003160(TextState *text, int code, void *tiles, int x, int y, int size) {
    int glyphBytes;
    int rowBytes;
    char *base = 0;

    if (gTextSettings.halfWidth != 0 || code < 0x80) {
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
    } else {
        if (code >= 0x889f) {
            code = GetLevel1Index(((u16)code >> 8) & 0xff, code & 0xff);
        } else {
            code = GetSymbolIndex(((u16)code >> 8) & 0xff, code & 0xff);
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
    }
    if (base == 0) {
        return;
    }
    base += glyphBytes * code;
    func_020052d8(base, x, y, size, text->unk0, tiles, rowBytes);
}
