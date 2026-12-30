#include "../game/text.h"

void func_02002b84(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_02002d80(text, code, tiles, x, y, size);
    } else {
        func_02002be0(text, code, tiles, x, y, size);
    }
}
