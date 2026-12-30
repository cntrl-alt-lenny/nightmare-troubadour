#include "game/ov006_shared.h"
#include <nitro/mi.h>

typedef struct TextState TextState;
typedef struct {
    int values[2];
} IntPair;

extern const IntPair data_ov006_021bf154;
extern const IntPair data_ov006_021bf15c;
extern TextState data_02093df0;

extern void *G2S_GetBG3CharPtr(void);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern char *GameText_Get(int id);
extern int func_02000d5c(const char *string, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

int func_ov006_021bc7d0(Ov006_021bb7dc *self) {
    char *tiles = (char *)G2S_GetBG3CharPtr() + 0xa0;
    int i;
    IntPair ids, centers;

    MI_CpuClearFast(tiles, 0xae0);
    ids = data_ov006_021bf154;
    centers = data_ov006_021bf15c;
    Text_SetSpacing(&data_02093df0, 0, 12);
    for (i = 0; i < 2; i++) {
        char *string = GameText_Get(ids.values[i] + 0x28a);
        int x = centers.values[i] - func_02000d5c(string, 12) / 2;

        if (x < 0) {
            x = 0;
        }
        Text_DrawWithOutline(&data_02093df0, string, tiles, x + 1, 4, 12);
    }
    return 1;
}
