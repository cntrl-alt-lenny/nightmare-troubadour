#include <nitro/mi.h>
#include "../game/card_text.h"

extern TextState data_021a9e00;
extern const char data_0206910c[];
extern u32 Card_GetType(int id);
extern u32 Card_GetKind(int id);
extern char *DialogText_Get(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern char *func_020278fc(int id);

void func_020286f0(int nextPage) {
    char *tiles;
    char *string;

    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(gCardText.unk60) + 0x19e0, 0x2d20);
    if (nextPage && *(string = gCardText.description.rest)) {
        Text_InitArea(&data_021a9e00, 19, 19);
        Text_DrawWithOutline(&data_021a9e00, string, tiles, 2, 1, 12);
    } else {
        Text_InitArea(&data_021a9e00, 19, 19);
        gCardText.description.y = 1;
        if (Card_IsMonster(gCardText.unk04)) {
            char buffer[64];
            int type = Card_GetType(gCardText.unk04);
            int kind = Card_GetKind(gCardText.unk04);

            sprintf(buffer, data_0206910c, DialogText_Get(0x20d), Card_GetTypeName(type),
                    Card_GetKindName(kind), DialogText_Get(0x20e));
            Text_DrawWithOutline(&data_021a9e00, buffer, tiles, 2, 1, 12);
        }
        Text_DrawWithOutline(&data_021a9e00, func_020278fc(gCardText.unk04), tiles, 2, gCardText.description.y, 12);
        gCardText.phase = !Text_IsFinished(&data_021a9e00);
    }
    Text_WriteMap(&data_021a9e00, Layer_GetMap(gCardText.unk60) + 0x6c, 0xcf, 10);
}
