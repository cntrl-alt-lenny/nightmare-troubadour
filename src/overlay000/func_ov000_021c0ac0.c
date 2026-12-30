#include "game/memory_clear.h"
#include "game/scene2d.h"

typedef struct {
    u32 width, height;
    char pad8[0x14];
    unsigned char delay;
    char pad1d[0x17];
} TextStateView;

typedef struct {
    char pad0[0xa8];
    TextStateView unka8;
    TextStateView unkdc;
    char pad110[0x18];
    int unk128;
    u32 kind : 2;
    u32 unk12c_2 : 19;
    u32 choice : 4;
    u32 unk12c_25 : 7;
} Story;

typedef struct {
    u8 x, y, width, height;
} Window;
typedef struct {
    Window heading;
    Window window;
} Menu;
typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

extern Story data_ov000_0225cf5c;
extern Menu data_ov000_021c7c04[];
extern Struct_02096fa8 data_02096fa8;
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void Ov000_ShowPlanes(int screen, int planes);

void func_ov000_021c0ac0(char *heading, char *choices) {
    Story *story = &data_ov000_0225cf5c;
    Menu *layout = &data_ov000_021c7c04[story->kind];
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
        TextStateView *text = &story->unka8;
        address = (char *)(tiles + (u32)Layer_GetTiles(3));
        Text_InitArea((TextState *)text, layout->heading.width, layout->heading.height);
        Text_SetWidthModeForLanguage(data_02096fa8.language);
        Text_SetSpacing((TextState *)text, 0, 14);
        Text_DrawWithOutline((TextState *)text, heading, address, 1, 1, 12);
        map = Layer_GetMap(3);
        map += layout->heading.x + layout->heading.y * 32;
        Text_WriteMap((TextState *)text, map, tiles >> 5, 2);
    }
    if (choices) {
        char *address;
        TextStateView *text = &story->unkdc;
        int next = tiles + 0xc80;
        address = (char *)(next + (u32)Layer_GetTiles(3));
        Text_InitArea((TextState *)text, layout->window.width, layout->window.height);
        Text_SetWidthModeForLanguage(data_02096fa8.language);
        Text_SetSpacing((TextState *)text, 0, 16);
        Text_DrawWithOutline((TextState *)text, choices, address, 1, 1, 12);
        map = Layer_GetMap(3);
        map += layout->window.x + layout->window.y * 32;
        Text_WriteMap((TextState *)text, map, next >> 5, 2);
    }
    Ov000_ShowPlanes(0, 8);
}
