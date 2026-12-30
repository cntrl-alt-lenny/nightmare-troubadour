#include "../game/text.h"

void func_02002b54(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_02002d50(text, code, tiles, x, y, size);
    } else {
        func_02002bb0(text, code, tiles, x, y, size);
    }
}
