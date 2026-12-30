#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/scene2d.h"

extern Ov000_0225cf5c data_ov000_0225cf5c;
extern Main_02096fa8 data_02096fa8;

extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);
extern void func_ov000_021c0f28(void);
extern void func_020013a8(TextState *text, char *string, char *tiles, int arg3, int arg4, int arg5);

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
        memory = tiles + (int)Layer_GetTiles(8);
        Text_InitArea(text, 12, 3);
        Text_SetWidthModeForLanguage(data_02096fa8.language);
        func_ov000_021c0f28();
        func_020013a8(text, name, (char *)memory, 3, 4, 12);
        Text_WriteMap(text, Layer_GetMap(8) + 0x1e1, tiles >> 5, 1);
    } else {
        func_ov000_021c0f28();
    }
}
