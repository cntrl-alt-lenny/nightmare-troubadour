#include "game/text.h"

void Text_Layout(TextState *text, const char *string, char *tiles, int x, int y, int size,
    DrawGlyph draw) {
    if (gTextSettings.halfWidth != 0) {
        func_02001ec0(text, string, tiles, x, y, size, draw);
    } else {
        Text_LayoutMixedWidth(text, string, tiles, x, y, size, draw);
    }
}
