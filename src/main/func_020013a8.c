typedef unsigned int u32;
typedef struct TextState TextState;

typedef void (*DrawGlyph)(TextState *text, int code, char *tiles, int x, int y, int size);

extern void Text_SetPadding(TextState *text, u32 right, u32 bottom);
extern void Text_Layout(TextState *text, const char *string, char *tiles, int x, int y,
    int size, DrawGlyph draw);
extern void func_02003160(TextState *text, int code, char *tiles, int x, int y, int size);
extern void func_02002f68(TextState *text, int code, char *tiles, int x, int y, int size);
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);

void func_020013a8(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    Text_SetPadding(text, 0, 0);
    Text_Layout(text, string, tiles, x + 2, y + 2, size, func_02003160);
    Text_SetPadding(text, 1, 0);
    Text_Layout(text, string, tiles, x + 1, y + 2, size, func_02003160);
    Text_SetPadding(text, 0, 1);
    Text_Layout(text, string, tiles, x + 2, y + 1, size, func_02003160);
    Text_SetPadding(text, 2, 2);
    Text_Layout(text, string, tiles, x - 1, y - 1, size, func_02002f68);
    Text_SetPadding(text, 2, 1);
    Text_Layout(text, string, tiles, x - 1, y, size, func_02002f68);
    Text_SetPadding(text, 2, 0);
    Text_Layout(text, string, tiles, x - 1, y + 1, size, func_02002f68);
    Text_SetPadding(text, 2, 2);
    Text_Layout(text, string, tiles, x, y, size, Text_DrawGlyph);
}
