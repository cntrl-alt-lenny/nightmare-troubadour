#ifndef GAME_TEXT_H_
#define GAME_TEXT_H_

#include "game/types.h"
#include "scene2d.h"

typedef struct {
    int halfWidth;
    char unk04[0x10ec];
} TextSettings;
extern TextSettings gTextSettings;

#define TEXT_SPACE_WIDTH 0x01000000

extern char *data_02092508[9][2];

typedef void (*DrawGlyph)(TextState *text, int code, char *tiles, int x, int y, int size);
extern void Text_Layout(TextState *text, const char *string, char *tiles, int x, int y, int size,
    DrawGlyph draw);
extern void Text_SetPadding(TextState *text, u32 right, u32 bottom);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_DrawGlyph(TextState *text, int code, char *tiles, int x, int y, int size);
extern void Text_SkipGlyph(TextState *text, int code, char *tiles, int x, int y, int size);

extern void func_02003498(TextState *text, int code, char *tiles, int x, int y,
    int size);
extern void Text_DrawMixedGlyph4bpp(TextState *text, int code, char *tiles, int x, int y, int size);
extern void func_02002e90(TextState *text, int code, char *tiles, int x, int y, int size);
/* Fetch a glyph from the sheet or the file cache. */
extern int Text_IsForbiddenLineStart(const unsigned char *text);
extern void Text_LayoutMixedWidth(TextState *ctx, const char *text, char *tiles, int baseX, int y,
    int size, DrawGlyph draw);

void func_02002b84(TextState *text, int code, char *tiles, int x, int y, int size);
void func_02002be0(TextState *text, int code, char *tiles, int x, int y, int size);
void func_02002d80(TextState *text, int code, char *tiles, int x, int y, int size);
void func_02003088(TextState *text, int code, char *tiles, int x, int y, int size);
#endif /* GAME_TEXT_H_ */
