#include "../game/text.h"
extern int data_020924a0;

void func_020012fc(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    data_020924a0 = 15;
    Text_Layout(text, string, tiles, x, y, size, func_02002b54);
}
