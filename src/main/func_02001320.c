#include "game/text.h"
extern int data_02093dc0;

void func_02001320(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    data_02093dc0 = 15;
    Text_LayoutMixedWidth(text, string, tiles, x, y, size, func_02002cb8);
}
