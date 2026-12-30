#include "game/text.h"

extern void func_020025fc(TextState *text, int code, char *tiles, int x, int y, int size);

void func_020011ec(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_02001ec0(text, string, tiles, x, y, size, func_020025fc);
    } else {
        Text_LayoutMixedWidth(text, string, tiles, x, y, size, func_020025fc);
    }
}
