#include "game/text.h"

void func_02002c5c(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_02002e58(text, code, tiles, x, y, size);
    } else {
        func_02002cb8(text, code, tiles, x, y, size);
    }
}
