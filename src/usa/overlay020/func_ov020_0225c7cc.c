#include "../game/ov020_dialog.h"

extern void Touch_GetPoint(int *x, int *y);
extern void Touch_GetStartPoint(int *x, int *y);
extern int func_ov020_0225ca80(Ov020Dialog *dialog);

int func_ov020_0225c7cc(Ov020Dialog *dialog, int arg1) {
    int x, y;
    int height, top;

    if (arg1) {
        Touch_GetPoint(&x, &y);
    } else {
        Touch_GetStartPoint(&x, &y);
    }
    height = dialog->height * 8;
    top = func_ov020_0225ca80(dialog);
    if (dialog->mode < 0) {
        return (x >= 0x18 && x < 0xe8) && (y >= top + 6 && y < top + height - 4);
    }
    if (dialog->mode == 0xb) {
        return x >= 0x10 && x < 0xf0;
    }
    return (x >= 0x10 && x < 0xf0) && (y >= top && y < top + height);
}
