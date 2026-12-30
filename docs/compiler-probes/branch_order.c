/* main 0x02005a5c, Text_SetSpaceWidth: the long branch first and the short one in the `else`. The other way round
 * 1.2 puts conditions on both and leaves no `bxlt`. */
typedef struct { int f0[6], space, f1c; unsigned int flags; } Text;

void Text_SetSpaceWidth(Text *text, int width) {
#ifndef OTHER
    if (width >= 0) {
        text->space = width & 0xff;
        text->flags |= 0x1000000;
    } else {
        text->flags &= ~0x1000000;
    }
#else
    if (width < 0) {
        text->flags &= ~0x1000000;
        return;
    }
    text->space = width & 0xff;
    text->flags |= 0x1000000;
#endif
}
