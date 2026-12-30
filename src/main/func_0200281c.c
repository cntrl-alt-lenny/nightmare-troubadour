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

extern void func_0200366c(char *src, int x, int y, int size, int tilesPerRow, char *tiles,
    int rowBytes);

static inline int SecondLevelIndex(u8 high, u8 low) {
    return (high - 0x88 - (high >= 0xe0 ? 0x40 : 0)) * 188 + (low + 0x170) - (low >> 7);
}

static inline int FirstLevelIndex(u8 high, u8 low) {
    return (high - 0x81) * 188 + (low - 0x40) - (low >> 7);
}

void func_0200281c(TextState *text, int code, char *tiles, int x, int y, int size) {
    int glyphBytes;
    int rowBytes;
    char *base;

    if (code >= 0x80 && gTextSettings.halfWidth == 0) {
        if (code >= 0x889f) {
            code = SecondLevelIndex(((u16)code >> 8) & 0xff, code & 0xff);
        } else {
            code = FirstLevelIndex(((u16)code >> 8) & 0xff, code & 0xff);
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
    } else {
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
    }
    base += glyphBytes * code;
    func_0200366c(base, x, y, size, text->unk0, tiles, rowBytes);
}
