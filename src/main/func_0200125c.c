typedef struct TextState TextState;

typedef struct {
    int halfWidth;
} TextSettings;

extern TextSettings gTextSettings;

extern void func_020012b8(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void func_020012ec(TextState *text, const char *string, char *tiles, int x, int y, int size);

void func_0200125c(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_020012b8(text, string, tiles, x, y, size);
    } else {
        func_020012ec(text, string, tiles, x, y, size);
    }
}
