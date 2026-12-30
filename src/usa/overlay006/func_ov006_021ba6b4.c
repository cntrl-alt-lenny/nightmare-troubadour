#include "../game/ov006_shared.h"
#include <nitro/mi.h>

typedef struct TextState TextState;
typedef struct {
    int values[2];
} IntPair;

extern const IntPair data_ov006_021bd03c;
extern const IntPair data_ov006_021bd034;
extern TextState data_02092530;

extern void *G2S_GetBG3CharPtr(void);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern char *GameText_Get(int id);
extern int func_02000cf4(const char *string, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

int func_ov006_021ba6b4(Ov006_021bb7dc *self) {
    char *tiles = (char *)G2S_GetBG3CharPtr() + 0xa0;
    int i;
    IntPair ids, centers;

    MI_CpuClearFast(tiles, 0xae0);
    ids = data_ov006_021bd03c;
    centers = data_ov006_021bd034;
    Text_SetSpacing(&data_02092530, 0, 12);
    for (i = 0; i < 2; i++) {
        char *string = GameText_Get(ids.values[i] + 0x28a);
        int x = centers.values[i] - func_02000cf4(string, 12) / 2;

        if (x < 0) {
            x = 0;
        }
        Text_DrawWithOutline(&data_02092530, string, tiles, x + 1, 4, 12);
    }
    return 1;
}
