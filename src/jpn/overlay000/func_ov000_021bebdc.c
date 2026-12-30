#include "../game/ov000_shared.h"
#include "../game/save.h"

extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);
extern void func_ov000_021bed68(void);
extern void func_02001340(TextState *text, const char *string, char *tiles, int arg3, int arg4, int arg5);

void func_ov000_021bebdc(char *name) {
    Ov000_0225cf5c *story = &data_ov000_02271ddc;
    char *memory;
    int tiles;
    TextState *text;

    if (name != 0) {
        story->unk114 = name;
        tiles = story->unk124;
        text = &story->unk40;
        if (tiles == 0) {
            tiles = 0x20;
        }
        /* The byte offset precedes the tile base in the address sum. */
        memory = (char *)(tiles + (u32)Layer_GetTiles(8));
        Text_InitArea(text, 12, 3);
        Text_SetWidthModeForLanguage(gSave.language);
        func_ov000_021bed68();
        func_02001340(text, name, memory, 3, 4, 12);
        Text_WriteMap(text, Layer_GetMap(8) + 0x1e1, tiles >> 5, 1);
    } else {
        func_ov000_021bed68();
    }
}
