typedef unsigned int u32;

typedef struct {
    int width;
    int height;
    int x;
    int y;
    char pad10[0x24];
} TextState;

typedef void (*DrawGlyph)(TextState *text, int code, char *tiles, int x, int y, int size);

extern void Text_SetPadding(TextState *text, u32 right, u32 bottom);
extern void Text_Layout(TextState *text, const char *string, char *tiles, int x, int y, int size,
    DrawGlyph draw);
extern void func_02002304(TextState *text, int code, char *tiles, int x, int y, int size);
extern void func_02002524(TextState *text, int code, char *tiles, int x, int y, int size);

void func_02000f68(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    Text_SetPadding(text, 0, 0);
    Text_Layout(text, string, tiles, x + 1, y + 1, size, func_02002304);
    Text_SetPadding(text, 2, 2);
    Text_Layout(text, string, tiles, x - 1, y - 1, size, func_02002304);
    Text_SetPadding(text, 1, 2);
    Text_Layout(text, string, tiles, x, y - 1, size, func_02002304);
    Text_SetPadding(text, 0, 2);
    Text_Layout(text, string, tiles, x + 1, y - 1, size, func_02002304);
    Text_SetPadding(text, 2, 1);
    Text_Layout(text, string, tiles, x - 1, y, size, func_02002304);
    Text_SetPadding(text, 0, 1);
    Text_Layout(text, string, tiles, x + 1, y, size, func_02002304);
    Text_SetPadding(text, 2, 0);
    Text_Layout(text, string, tiles, x - 1, y + 1, size, func_02002304);
    Text_SetPadding(text, 1, 0);
    Text_Layout(text, string, tiles, x, y + 1, size, func_02002304);
    Text_SetPadding(text, 1, 1);
    Text_Layout(text, string, tiles, x, y, size, func_02002524);
}
