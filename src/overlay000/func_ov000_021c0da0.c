#include "game/ov000_shared.h"
#include "game/save.h"

extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);
extern void func_ov000_021c0f28(void);
extern void func_020013a8(TextState *text, const char *string, char *tiles, int arg3, int arg4, int arg5);

void func_ov000_021c0da0(char *name) {
    Ov000_0225cf5c *story = &data_ov000_0225cf5c;
    int memory;
    int tiles;
    TextState *text;

    if (name != 0) {
        story->unk114 = name;
        tiles = story->unk124;
        text = &story->unk40;
        if (tiles == 0) {
            tiles = 0x20;
        }
        /* Pointer addition reverses the operands of the tile address calculation. */
        memory = tiles + (int)Layer_GetTiles(8);
        Text_InitArea(text, 12, 3);
        Text_SetWidthModeForLanguage(gSave.language);
        func_ov000_021c0f28();
        func_020013a8(text, name, (char *)memory, 3, 4, 12);
        Text_WriteMap(text, Layer_GetMap(8) + 0x1e1, tiles >> 5, 1);
    } else {
        func_ov000_021c0f28();
    }
}
