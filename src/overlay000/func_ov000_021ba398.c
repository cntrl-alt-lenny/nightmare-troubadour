#include "game/ov000_object.h"
#include "game/scene2d.h"

extern unsigned int func_ov000_021bacec(int index);
typedef void (*DrawText)(TextState *text, const char *string, char *tiles, int x, int y, int size);

extern void func_02000db4(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern Ov000Texture *func_ov000_021ba414(int, int, const char *, int, int, int, int, unsigned int, unsigned int, int, DrawText);

Ov000Texture *func_ov000_021ba398(int a, int b, int index, const char *text, int d, int e, int f)
{
    unsigned int first = func_ov000_021bacec(index);

    return func_ov000_021ba414(a, b, text, d, e, f, 1, first, func_ov000_021bacec(2), 0x40, func_02000db4);
}
