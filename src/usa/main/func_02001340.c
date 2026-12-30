#include "../game/text.h"
void func_02001340(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    Text_SetPadding(text, 0, 0);
    Text_Layout(text, string, tiles, x + 2, y + 2, size, func_02003088);
    Text_SetPadding(text, 1, 0);
    Text_Layout(text, string, tiles, x + 1, y + 2, size, func_02003088);
    Text_SetPadding(text, 0, 1);
    Text_Layout(text, string, tiles, x + 2, y + 1, size, func_02003088);
    Text_SetPadding(text, 2, 2);
    Text_Layout(text, string, tiles, x - 1, y - 1, size, func_02002e90);
    Text_SetPadding(text, 2, 1);
    Text_Layout(text, string, tiles, x - 1, y, size, func_02002e90);
    Text_SetPadding(text, 2, 0);
    Text_Layout(text, string, tiles, x - 1, y + 1, size, func_02002e90);
    Text_SetPadding(text, 2, 2);
    Text_Layout(text, string, tiles, x, y, size, Text_DrawGlyph);
}
