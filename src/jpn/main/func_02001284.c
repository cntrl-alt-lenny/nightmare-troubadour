#include "../game/text.h"

extern void func_02002934(TextState *text, int code, char *tiles, int x, int y, int size);

void func_02001284(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    Text_LayoutMixedWidth(text, string, tiles, x, y, size, func_02002934);
}
