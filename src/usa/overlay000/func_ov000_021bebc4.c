#include "../game/ov000_shared.h"
#include "../game/save.h"

extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void func_0200597c(TextState *text, int delay);
extern void func_ov000_021bee18(void);

void func_ov000_021bebc4(char *string, int waits) {
    int tiles;
    Ov000_0225cf5c *story = &data_ov000_02273fbc;
    char *memory;
    TextState *text;

    if (string != 0) {
        story->unk118 = string;
        tiles = story->unk124;
        text = &story->unk74;
        if (tiles == 0) {
            tiles = 0x4a0;
        }
        /* The byte offset precedes the tile base in the address sum. */
        memory = (char *)(tiles + (u32)Layer_GetTiles(8));
        Text_InitArea(text, 28, 6);
        Text_SetWidthModeForLanguage(gSave.language);
        Text_SetSpacing(text, 0, 14);
        func_0200597c(text, 0);
        func_ov000_021bee18();
        Text_StartTyping(text, string, memory, 5, 1, 12, Text_DrawWithOutline);
        Text_WriteMap(text, Layer_GetMap(8) + 0x241, tiles >> 5, 0);
        if (waits) {
            story->waitsForKey = 1;
        } else {
            story->waitsForKey = 0;
        }
    } else {
        func_ov000_021bee18();
    }
}
