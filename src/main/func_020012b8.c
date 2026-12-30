#include "game/text.h"

extern void func_02002a3c(TextState *text, int code, char *tiles, int x, int y, int size);

void func_020012b8(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    func_02001ec0(text, string, tiles, x, y, size, func_02002a3c);
}
