#include "game/text.h"

extern void func_02002a3c(TextState *text, int code, char *tiles, int x, int y, int size);

void func_020012ec(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    Text_LayoutMixedWidth(text, string, tiles, x, y, size, func_02002a3c);
}
