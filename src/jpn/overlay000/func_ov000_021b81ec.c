#include "../game/ov000_object.h"
#include "../game/scene2d.h"

extern unsigned int func_ov000_021b8b40(int index);
typedef void (*DrawText)(TextState *text, const char *string, char *tiles, int x, int y, int size);

extern void func_02000d4c(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern Ov000Texture *func_ov000_021b8268(int, int, const char *, int, int, int, int, unsigned int, unsigned int, int, DrawText);

Ov000Texture *func_ov000_021b81ec(int a, int b, int index, const char *text, int d, int e, int f)
{
    unsigned int first = func_ov000_021b8b40(index);

    return func_ov000_021b8268(a, b, text, d, e, f, 1, first, func_ov000_021b8b40(2), 0x40, func_02000d4c);
}
