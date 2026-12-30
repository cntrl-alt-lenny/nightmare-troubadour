typedef struct {
    int width;
    int height;
    int x;
    int y;
    char pad10[0x24];
} TextState;

typedef void (*DrawGlyph)(TextState *text, int code, char *tiles, int x, int y, int size);

extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Layout(TextState *text, const char *string, char *tiles, int x, int y, int size,
    DrawGlyph draw);
extern void Text_SkipGlyph(int *unused0, int unused1, int unused2, int unused3, int unused4, int unused5);

int func_02000d5c(const char *string, int size) {
    TextState text;

    Text_InitArea(&text, 32, 2);
    Text_Layout(&text, string, 0, 0, 0, size, (DrawGlyph)Text_SkipGlyph);
    return text.x;
}
