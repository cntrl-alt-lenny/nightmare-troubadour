#include <nitro/g2.h>

typedef unsigned int u32;

typedef struct TextState {
    int unk0;
    int unk4;
    int x;
    int y;
} TextState;

typedef struct Dialog {
    int unk0;
    int unk4;
    char pad8[0x18];
    int count;
    int unk24;
    int row;
} Dialog;

extern TextState data_02093df0;

extern int func_ov020_021b9da4(int index);
extern char *DialogText_Get(int index);
extern char *Card_GetName(int id);
extern int Runtime_GetStringLength(const unsigned char *s);
extern void Text_InitArea(TextState *text, int width, int height);
extern void func_02001364(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov020_02260a1c(Dialog *dialog) {
    char *longest = 0;
    int maxLength = 0;
    int i;
    char *tiles;

    for (i = 0; i < dialog->count; i++) {
        int id = func_ov020_021b9da4(i);
        if (id) {
            char *text;
            int length;
            if (dialog->unk4 > 0) {
                text = DialogText_Get(id);
            } else {
                text = Card_GetName(id);
            }
            length = Runtime_GetStringLength((const unsigned char *)text);
            if (maxLength < length) {
                maxLength = length;
                longest = text;
            }
        }
    }
    tiles = (char *)G2S_GetBG2CharPtr() + (((dialog->row << 5) + 1) << 6);
    Text_InitArea(&data_02093df0, 0x18, 0x12);
    func_02001364(&data_02093df0, longest, tiles, 0, 4, 0xc);
    return (int)((u32)((data_02093df0.x != 0 ? 1 : 0) * 0xc + data_02093df0.y + 7) >> 3) - 1;
}
