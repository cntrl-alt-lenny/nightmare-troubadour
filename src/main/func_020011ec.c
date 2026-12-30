typedef struct TextState TextState;

typedef struct {
    int halfWidth;
} TextSettings;

typedef void (*DrawGlyph)(TextState *text, int code, char *tiles, int x, int y, int size);

extern TextSettings gTextSettings;

extern void func_020025fc(TextState *text, int code, char *tiles, int x, int y, int size);
extern void func_02001ec0(TextState *text, const char *string, char *tiles, int x, int y, int size,
    DrawGlyph draw);
extern void Text_LayoutMixedWidth(TextState *text, const char *string, char *tiles, int x, int y,
    int size, DrawGlyph draw);

void func_020011ec(TextState *text, const char *string, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        func_02001ec0(text, string, tiles, x, y, size, func_020025fc);
    } else {
        Text_LayoutMixedWidth(text, string, tiles, x, y, size, func_020025fc);
    }
}
