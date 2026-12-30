#include "../game/text.h"

extern void func_02001e58(TextState *ctx, const char *text, char *tiles, int x, int y,
    int size, DrawGlyph draw);

extern void func_02002934(TextState *text, int code, char *tiles, int x, int y, int size);

void func_02001250(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    func_02001e58(text, string, tiles, x, y, size, func_02002934);
}
