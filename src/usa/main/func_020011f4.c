#include "../game/text.h"

extern void func_02001250(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void func_02001284(TextState *text, const char *string, char *tiles, int x, int y, int size);

void func_020011f4(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_02001250(text, string, tiles, x, y, size);
    } else {
        func_02001284(text, string, tiles, x, y, size);
    }
}
