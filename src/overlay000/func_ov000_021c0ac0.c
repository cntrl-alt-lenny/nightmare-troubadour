#include "game/memory_clear.h"
#include "game/ov000_shared.h"
#include "game/save.h"
#include "game/scene2d.h"

typedef struct {
    u8 x, y, width, height;
} Window;
typedef struct {
    Window heading;
    Window window;
} Menu;

extern Menu data_ov000_021c7c04[];
extern u16 *Layer_GetMap(int layer);
/* Pointer addition reverses the operands of the tile address calculation. */
extern void *Layer_GetTiles(int layer);
extern void Ov000_ShowPlanes(int screen, int planes);

void func_ov000_021c0ac0(char *heading, char *choices) {
    Ov000_0225cf5c *story = &data_ov000_0225cf5c;
    Menu *layout = &data_ov000_021c7c04[story->unk12c_0];
    int tiles;
    u16 *map;

    if (data_ov000_0225cf5c.unk128)
        tiles = story->unk128 + 0x840;
    else
        tiles = 0x20;
    MI_CpuClearFast(Layer_GetMap(3), 0x800);
    MI_CpuClearFast((char *)(tiles + (u32)Layer_GetTiles(3)), 0x1640);

    if (heading) {
        char *address;
        TextState *text = &story->unka8;
        address = (char *)(tiles + (u32)Layer_GetTiles(3));
        Text_InitArea(text, layout->heading.width, layout->heading.height);
        Text_SetWidthModeForLanguage(gSave.language);
        Text_SetSpacing(text, 0, 14);
        Text_DrawWithOutline(text, heading, address, 1, 1, 12);
        map = Layer_GetMap(3);
        map += layout->heading.x + layout->heading.y * 32;
        Text_WriteMap(text, map, tiles >> 5, 2);
    }
    if (choices) {
        char *address;
        TextState *text = &story->unkdc;
        int next = tiles + 0xc80;
        address = (char *)(next + (u32)Layer_GetTiles(3));
        Text_InitArea(text, layout->window.width, layout->window.height);
        Text_SetWidthModeForLanguage(gSave.language);
        Text_SetSpacing(text, 0, 16);
        Text_DrawWithOutline(text, choices, address, 1, 1, 12);
        map = Layer_GetMap(3);
        map += layout->window.x + layout->window.y * 32;
        Text_WriteMap(text, map, next >> 5, 2);
    }
    Ov000_ShowPlanes(0, 8);
}
