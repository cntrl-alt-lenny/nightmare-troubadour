#include "../game/text.h"

extern void func_02001e58(TextState *ctx, const char *text, char *tiles, int x, int y,
    int size, DrawGlyph draw);

void Text_Layout(TextState *text, const char *string, char *tiles, int x, int y, int size,
    DrawGlyph draw) {
    if (gTextSettings.halfWidth != 0) {
        func_02001e58(text, string, tiles, x, y, size, draw);
    } else {
        Text_LayoutMixedWidth(text, string, tiles, x, y, size, draw);
    }
}
