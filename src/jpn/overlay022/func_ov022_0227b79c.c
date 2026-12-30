#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/ov022_shared.h"

typedef struct TextState TextState;

extern TextState data_020924d0;

extern void Text_SetWidthModeForLanguage(int language);
extern void Text_InitArea(TextState *text, int width, int height);
extern void *Vram_GetSubBg1TileBase(void);
extern char *Card_GetName(int id);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern unsigned short *G2S_GetBG1ScrPtr(void);

void func_ov022_0227b79c(int mode) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;
    int i;
    int firstTile;

    Text_SetWidthModeForLanguage(gSave.language);
    for (i = 0; i < 2; i++) {
        int card = 0;
        int x, y;
        u16 *map;

        if (mode == 1) {
            card = scene->unk11CC[i][scene->unk1204[i]].id;
        }
        if (mode == 2) {
            card = scene->unk11CC[1 - i][scene->unk1204[1 - i]].id;
        }
        firstTile = 0x101 + i * 0x60;
        Text_InitArea(&data_020924d0, 0x20, 3);
        MI_CpuClearFast((char *)Vram_GetSubBg1TileBase() + firstTile * 0x20, 0xc00);
        Text_DrawWithOutline(&data_020924d0, Card_GetName(card),
                             (char *)Vram_GetSubBg1TileBase() + firstTile * 0x20, 2, 5 - i * 4, 12);
        map = G2S_GetBG1ScrPtr() + (15 - i * 9) * 0x20 + 11;
        for (y = 0; y < 2; y++) {
            for (x = 0; x < 0x12; x++) {
                map[x + y * 0x20] = x + (firstTile + y * 0x20);
            }
        }
    }
}
