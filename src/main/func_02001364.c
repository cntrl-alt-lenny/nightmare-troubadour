#include "game/text.h"
extern int data_02093dc0;

void func_02001364(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    data_02093dc0 = 15;
    Text_Layout(text, string, tiles, x, y, size, func_02002c5c);
}
