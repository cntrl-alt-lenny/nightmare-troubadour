#include "game/scene2d.h"
#include "game/ov020_dialog.h"

typedef struct {
    int v[2];
} RowPositions;

extern const RowPositions data_ov020_0227e808;

extern void func_ov020_0225e200(Ov020Dialog *dialog);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov020_0225ed84(Ov020Dialog *dialog);
extern u32 Touch_IsPressed(void);
extern int func_ov020_02262988(Ov020DialogButton *button, int x, int y);
extern int func_ov020_0225f738(Ov020Dialog *dialog, int index);
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void func_ov020_0226282c(Ov020DialogButton *button);

void func_ov020_0225ddd4(Ov020Dialog *dialog) {
    int x, y;
    int oldIndex, oldSelection;
    int i, spacing;
    int j;

    if (dialog->mode < 0) {
        func_ov020_0225e200(dialog);
        return;
    }
    oldIndex = dialog->index;
    oldSelection = dialog->selection;
    Touch_GetPoint(&x, &y);
    y -= func_ov020_0225ed84(dialog);
    switch (dialog->mode) {
    case 3:
        if (Touch_IsPressed() && y >= dialog->row * 8 && y < dialog->row * 8 + 16) {
            int left;

            spacing = dialog->count < 4 ? 64 : 42;
            left = spacing * dialog->index + 32;
            if (x >= left && x < left + 64) {
                break;
            }
            for (i = dialog->index + 1; i < dialog->count; i++) {
                int left = i * spacing + 32;
                if (x >= left && x < left + 64) {
                    func_ov020_0225f06c(dialog, i);
                    dialog->index = i;
                    break;
                }
            }
            for (i = dialog->index - 1; i >= 0; i--) {
                int left = i * spacing + 32;
                if (x >= left && x < left + 64) {
                    func_ov020_0225f06c(dialog, i);
                    dialog->index = i;
                    break;
                }
            }
        }
        break;
    case 5: {
        int top = dialog->row * 8;
        if (y >= top && y < top + 32) {
            if (x >= 48 && x < 208 && (x - 48) % 16 != 0 && (y - top) % 16 != 0) {
                i = (y - top) / 16 * 10 + (x - 48) / 16;
                if (dialog->index != i) {
                    func_ov020_0225f06c(dialog, i);
                }
                dialog->index = i;
            } else {
                dialog->invalid = 1;
            }
        }
        break;
    }
    case 6:
    case 9:
        if (y >= dialog->row * 8 && y < dialog->row * 8 + 16) {
            if (x >= 52 && x < 196 && (x - 52) % 24 < 20) {
                i = (x - 52) / 24;
                if (dialog->index != i) {
                    func_ov020_0225f06c(dialog, i);
                }
                dialog->index = i;
            } else {
                dialog->invalid = 1;
            }
        }
        break;
    case 11: {
        RowPositions positions = data_ov020_0227e808;
        for (i = 0; i < 2; i++) {
            if (y >= positions.v[i] && y < positions.v[i] + 16) {
                dialog->index = i + 1;
                oldIndex = dialog->index;
            }
        }
        break;
    }
    }
    for (j = 0; j < dialog->options; j++) {
        if (func_ov020_02262988(&dialog->buttons[j], x, y)) {
            if (dialog->unk34 == 0) {
                dialog->selection = j;
            } else if (j == dialog->selection && func_ov020_0225f738(dialog, dialog->index) == 0) {
                continue;
            }
            if (Touch_IsHeld()) {
                dialog->buttons[j].highlight = 1;
                break;
            }
            if (func_02006590()) {
                func_ov020_0226282c(&dialog->buttons[j]);
            }
            break;
        }
    }
    if (oldIndex == dialog->index && oldSelection == dialog->selection) {
        return;
    }
    if (dialog->mode == 3) {
        Sound_PlayEffect(0x4c, -1, 0, 3);
    } else {
        Sound_PlayEffect(0x38, -1, 0, 3);
    }
}
