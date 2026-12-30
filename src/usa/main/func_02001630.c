#include "../game/text.h"

extern void func_02001e58(TextState *ctx, const char *text, char *tiles, int x, int y,
    int size, DrawGlyph draw);

void func_02001630(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    func_02001e58(text, string, tiles, x, y, size, func_02003498);
}
