#include "game/text.h"
int func_02000d5c(const char *string, int size) {
    TextState text;

    Text_InitArea(&text, 32, 2);
    Text_Layout(&text, string, 0, 0, 0, size, Text_SkipGlyph);
    return text.x;
}
