#include "../game/glyph_tiles.h"
#include "../game/text.h"
extern int data_02092500;

void func_02002d80(TextState *text, int code, char *tiles, int x, int y, int size) {
    int glyphBytes;
    int rowBytes;
    char *base = 0;

    switch (size) {
    case 8:
        glyphBytes = 32;
        base = data_02092508[0][0] + 0x80;
        rowBytes = 4;
        break;
    case 10:
        glyphBytes = 50;
        base = data_02092508[1][0] + 0x80;
        rowBytes = 5;
        break;
    case 12:
        glyphBytes = 72;
        base = data_02092508[2][0] + 0x80;
        rowBytes = 6;
        break;
    case 14:
        glyphBytes = 98;
        base = data_02092508[3][0] + 0x80;
        rowBytes = 7;
        break;
    case 16:
        glyphBytes = 128;
        base = data_02092508[4][0] + 0x80;
        rowBytes = 8;
        break;
    }
    if (base == 0) {
        return;
    }
    base += glyphBytes * code;
    func_02004ad0((const u8 *)base, x, y, size, data_02092500, text->width, (u32 *)tiles, rowBytes);
}
