#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct TextState TextState;
typedef struct {
    char pad0[0x18];
    int unk18;
    int unk1C;
    int unk20;
} Unk021bd1dc;

extern TextState data_02093df0;
extern char *G2_GetBG3CharPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern int Text_GetWidthWithSpaces(char *string, int size, int spaceWidth);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov004_021bd1dc(Unk021bd1dc *self, char *string, int arg) {
    MI_CpuClearFast(G2_GetBG3CharPtr(), 0x800);
    *(volatile u32 *)0x0400001c = 0x01ae01e0;
    if (string) {
        int width;
        Text_InitArea(&data_02093df0, 32, 2);
        Text_SetSpaceWidth(&data_02093df0, 5);
        width = Text_GetWidthWithSpaces(string, 14, 5);
        if (width > 255 || width <= 0) {
            Text_SetSpaceWidth(&data_02093df0, 4);
        }
        Text_Draw(&data_02093df0, string, G2_GetBG3CharPtr(), 1, 1, 14);
        Text_SetSpaceWidth(&data_02093df0, -1);
    }
    self->unk18 = 0;
    self->unk1C = 0;
    self->unk20 = arg;
    return 1;
}
