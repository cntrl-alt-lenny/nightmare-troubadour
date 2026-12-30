typedef struct TextState TextState;

extern void func_02000c64(int value, const char *format, void *buffer, int arg3);
extern void Text_DrawMixed4bpp(TextState *text, char *string, char *tiles, int x, int y, int size);

void func_02000c10(TextState *text, int value, const char *format, char *tiles, int x, int y, int size) {
    char buffer[0x24];

    func_02000c64(value, format, buffer, 0);
    Text_DrawMixed4bpp(text, buffer, tiles, x, y, size);
}
