#include "../game/text.h"

void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_02003468(text, code, tiles, x, y, size);
    } else {
        Text_DrawMixedGlyph4bpp(text, code, tiles, x, y, size);
    }
}
