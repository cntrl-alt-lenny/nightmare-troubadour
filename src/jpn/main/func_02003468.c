#include "../game/glyph_tiles.h"
#include "../game/text.h"
void func_02003468(TextState *text, int code, char *tiles, int x, int y, int size) {
    int glyphBytes;
    int rowBytes;
    char *base;

    switch (size) {
    case 8:
        glyphBytes = 32;
        base = data_020924a8[0][0] + 0x80;
        rowBytes = 4;
        break;
    case 10:
        glyphBytes = 50;
        base = data_020924a8[1][0] + 0x80;
        rowBytes = 5;
        break;
    case 12:
        glyphBytes = 72;
        base = data_020924a8[2][0] + 0x80;
        rowBytes = 6;
        break;
    case 14:
        glyphBytes = 98;
        base = data_020924a8[3][0] + 0x80;
        rowBytes = 7;
        break;
    case 16:
        glyphBytes = 128;
        base = data_020924a8[4][0] + 0x80;
        rowBytes = 8;
        break;
    default:
        return;
    }
    base += glyphBytes * code;
    func_02005510((const u8 *)base, x, y, size, text->width, (u32 *)tiles, rowBytes);
}
