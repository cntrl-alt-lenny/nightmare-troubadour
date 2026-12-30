typedef struct TextState TextState;

typedef struct {
    int halfWidth;
} TextSettings;

extern TextSettings gTextSettings;

extern void func_02002e58(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void func_02002cb8(TextState *text, const char *string, char *tiles, int x, int y, int size);

void func_02002c5c(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_02002e58(text, string, tiles, x, y, size);
    } else {
        func_02002cb8(text, string, tiles, x, y, size);
    }
}
