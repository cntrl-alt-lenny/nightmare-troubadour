typedef struct TextState TextState;

typedef void (*DrawGlyph)(TextState *text, int code, char *tiles, int x, int y, int size);

extern int data_02093dc0;

extern void func_02002cb8(TextState *text, int code, char *tiles, int x, int y, int size);
extern void Text_LayoutMixedWidth(TextState *text, const char *string, char *tiles, int x, int y,
    int size, DrawGlyph draw);

void func_02001320(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    data_02093dc0 = 15;
    Text_LayoutMixedWidth(text, string, tiles, x, y, size, func_02002cb8);
}
