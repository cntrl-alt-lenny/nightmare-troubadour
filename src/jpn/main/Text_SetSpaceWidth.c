typedef unsigned char u8;
typedef unsigned int u32;

#define TEXT_SPACE_WIDTH 0x1000000

typedef struct TextState {
    u8 pad0[0x18];
    int space;
    u8 delay;
    u8 pad1d[3];
    u32 flags;
} TextState;

/* A negative width restores the font's normal spacing. */
void Text_SetSpaceWidth(TextState *text, int width) {
    if (width >= 0) {
        text->space = width & 0xff;
        text->flags |= TEXT_SPACE_WIDTH;
    } else {
        text->flags &= ~TEXT_SPACE_WIDTH;
    }
}
