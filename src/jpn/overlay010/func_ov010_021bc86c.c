#include "../game/ov010_shared.h"
#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/text.h"
#include <nitro/g2.h>

extern TextState data_020924d0;
extern char data_ov010_021bd780[];
extern char data_ov010_021bd784[];

extern int OS_SPrintf(char *dst, const char *format, ...);
extern char *strcat(char *dst, const char *src);
extern int func_02000cf4(const char *string, int size);

int func_ov010_021bc86c(Ov010_021bf204 *info) {
    char text[64];
    char *tiles = (char *)G2_GetBG3CharPtr() + 0x1220;
    int x;

    MI_CpuClearFast(tiles, 0x800);
    if (info->isAllCards) {
        int percent;
        int perMille;

        perMille = info->perMille;
        percent = perMille / 10;
        if (percent >= 50) {
            OS_SPrintf(text, GameText_Get(0x1d0), info->owned, percent % 1000, perMille % 10);
            if (info->perMille / 10 >= 100) {
                strcat(text, gSave.language == 0 ? data_ov010_021bd780 : data_ov010_021bd784);
            }
        } else {
            OS_SPrintf(text, GameText_Get(0x1cf), info->owned);
        }
    } else {
        OS_SPrintf(text, GameText_Get(0x1ce), info->perMille / 10 % 1000);
        if (info->perMille / 10 >= 100) {
            strcat(text, gSave.language == 0 ? data_ov010_021bd780 : data_ov010_021bd784);
        }
    }
    x = 248 - func_02000cf4(text, 12);
    if (x < 0) {
        x = 0;
    }
    Text_InitArea(&data_020924d0, 32, 2);
    Text_Draw(&data_020924d0, text, tiles, x, 2, 12);
    Text_WriteMap(&data_020924d0, (u16 *)((char *)G2_GetBG3ScrPtr() + 0x580), 0x91, 2);
    return 1;
}
