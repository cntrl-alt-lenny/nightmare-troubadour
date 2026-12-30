#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/scene2d.h"

typedef void (*TextDrawView)(TextState *text, char *string, char *tiles, int x, int y, int size);

extern Ov000_0225cf5c data_ov000_0225cf5c;
extern Main_02096fa8 data_02096fa8;

extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void func_02005a54(TextState *text, int delay);
extern void func_ov000_021c0edc(void);

void func_ov000_021c0c8c(char *string, int waits) {
    int tiles;
    Ov000_0225cf5c *story = &data_ov000_0225cf5c;
    int memory;
    TextState *text;

    if (string != 0) {
        story->unk118 = string;
        tiles = story->unk124;
        text = &story->unk74;
        if (tiles == 0) {
            tiles = 0x4a0;
        }
        memory = tiles + (int)Layer_GetTiles(8);
        Text_InitArea(text, 28, 6);
        Text_SetWidthModeForLanguage(data_02096fa8.language);
        Text_SetSpacing(text, 0, 14);
        func_02005a54(text, 0);
        func_ov000_021c0edc();
        Text_StartTyping(text, string, (char *)memory, 5, 1, 12, Text_DrawWithOutline);
        Text_WriteMap(text, Layer_GetMap(8) + 0x241, tiles >> 5, 0);
        if (waits) {
            story->waitsForKey = 1;
        } else {
            story->waitsForKey = 0;
        }
    } else {
        func_ov000_021c0edc();
    }
}
