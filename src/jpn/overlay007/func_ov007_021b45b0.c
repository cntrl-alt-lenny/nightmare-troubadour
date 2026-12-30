#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/ov007_shared.h"

typedef struct TextState TextState;

extern TextState data_020924d0;
extern int data_ov007_021b6958[];
extern char *data_ov007_021b6804[];
extern char *data_ov007_021b66b0[];

extern void *G2S_GetBG3CharPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern int func_02000cf4(const char *string, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

int func_ov007_021b45b0(void *arg0, int row, int line) {
    int place = row % 16;
    char *tiles = (char *)G2S_GetBG3CharPtr() + 0x40;
    int text;
    int x;
    char *string;

    Text_InitArea(&data_020924d0, 30, 32);
    MI_CpuClearFast(tiles + place * 0x780, 0x780);
    if (line < 0) {
        return 1;
    }
    text = data_ov007_021b6958[line];
    if (text < 0) {
        return 1;
    }
    string = gSave.language == 0 ? data_ov007_021b6804[text] : data_ov007_021b66b0[text];
    x = 120 - func_02000cf4(string, 12) / 2;
    if (x < 1) {
        x = 1;
    }
    Text_DrawWithOutline(&data_020924d0, string, tiles, x, place * 16 + 1, 12);
    return 1;
}
