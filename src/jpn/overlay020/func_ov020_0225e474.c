#include "../game/ov020_dialog.h"
#include "../game/text.h"
#include <nitro/g2.h>

extern TextState data_020924d0;

extern int func_ov020_021b7c04(int index);
extern char *DialogText_Get(int index);
extern char *Card_GetName(int id);
extern int Runtime_GetStringLength(const char *s);
extern void func_020012fc(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov020_0225e474(Ov020Dialog *dialog) {
    char *longest = 0;
    int maxLength = 0;
    int i;
    char *tiles;

    for (i = 0; i < dialog->count; i++) {
        int id = func_ov020_021b7c04(i);
        if (id) {
            char *text;
            int length;
            if (dialog->mode > 0) {
                text = DialogText_Get(id);
            } else {
                text = Card_GetName(id);
            }
            length = Runtime_GetStringLength(text);
            if (maxLength < length) {
                maxLength = length;
                longest = text;
            }
        }
    }
    tiles = (char *)G2S_GetBG2CharPtr() + (((dialog->row << 5) + 1) << 6);
    Text_InitArea(&data_020924d0, 0x18, 0x12);
    func_020012fc(&data_020924d0, longest, tiles, 0, 4, 0xc);
    return (int)((u32)((data_020924d0.x != 0 ? 1 : 0) * 0xc + data_020924d0.y + 7) >> 3) - 1;
}
