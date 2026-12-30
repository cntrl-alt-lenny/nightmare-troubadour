#include "../game/scene2d.h"
#include "../game/ov020_position.h"
#include "../game/ov020_dialog.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

extern void func_ov020_0225cd68(Ov020Dialog *dialog, int index);
extern void func_ov020_0225ca98(Ov020Dialog *dialog);

extern void Touch_GetPoint(int *x, int *y);
extern int func_ov020_0225ca80(Ov020Dialog *dialog);
extern int Ov020_HandleSliderTouch(Ov020Slider *slider);
extern int func_ov020_021b7d8c(void);
extern u32 Touch_IsPressed(void);
extern void func_ov020_0225c318(Ov020Dialog *dialog, int arg1);
extern void func_ov020_0225a90c(Ov020Point *out, Ov020Dialog *dialog, int index);
extern int func_020063c0(void);
extern int func_ov020_021b7dfc(void);
extern void func_ov020_02260514(Ov020DialogButton *button);
extern int func_ov020_02260670(Ov020DialogButton *button, int x, int y);
extern int func_ov020_0225d424(Ov020Dialog *dialog, int index);
extern u32 Touch_IsHeld(void);
extern u32 func_020064b8(void);

void func_ov020_0225befc(Ov020Dialog *dialog) {
    int x, y;
    Ov020Point first, point, last;
    int i, visibleCount;

    Touch_GetPoint(&x, &y);
    y -= func_ov020_0225ca80(dialog);
    if (Ov020_HandleSliderTouch(&dialog->slider)) {
        int index = dialog->slider.shown ? dialog->slider.top : 0;
        if (dialog->unk24 != index) {
            dialog->unk24 = index;
            func_ov020_0225ca98(dialog);
        }
        return;
    }
    visibleCount = func_ov020_021b7d8c() > 6 ? 6 : func_ov020_021b7d8c();
    if (y >= 24 && y < 40 && x >= 36 && x < 228) {
        int index = (x - 36) / 24;
        if (Touch_IsPressed()) {
            func_ov020_0225c318(dialog, index);
            dialog->cursor = 0;
            func_0202d568(0x3a, -1, 0, 1);
            return;
        }
    }
    func_ov020_0225a90c(&point, dialog, 0);
    first = point;
    if (y >= first.y - 16 && y < first.y + 16) {
        int touchX = x;

        if (touchX < first.x - 16) {
            if (dialog->unk24 > 0) {
                if (--dialog->unk40 <= -16) {
                    dialog->unk40 = -8;
                    func_ov020_0225cd68(dialog, dialog->unk24 - 1);
                    func_0202d568(0x38, -1, 0, 3);
                    dialog->cursor = 0;
                }
            }
            return;
        }
        func_ov020_0225a90c(&last, dialog, visibleCount - 1);
        if (touchX < last.x + 16) {
            if ((touchX - (first.x - 20)) % 32 < 8) {
                dialog->invalid = 1;
            } else {
                int index = dialog->unk24 + (touchX - (first.x - 16)) / 32;
                if (dialog->index != index) {
                    func_ov020_0225cd68(dialog, index);
                    func_0202d568(0x38, -1, 0, 3);
                    dialog->cursor = 0;
                } else if (func_020063c0()) {
                    int limit = func_ov020_021b7dfc();
                    if (limit > 1) {
                        if (dialog->buttons[1].active) {
                            func_ov020_02260514(&dialog->buttons[1]);
                        } else if (dialog->buttons[2].active) {
                            func_ov020_02260514(&dialog->buttons[2]);
                        }
                    } else if (limit) {
                        func_ov020_02260514(&dialog->buttons[0]);
                    }
                }
                dialog->index = index;
            }
            dialog->unk40 = 0;
            return;
        }
        if (dialog->unk24 + 6 < func_ov020_021b7d8c()) {
            if (++dialog->unk40 >= 16) {
                dialog->unk40 = 8;
                func_ov020_0225cd68(dialog, dialog->unk24 + 6);
                func_0202d568(0x38, -1, 0, 3);
                dialog->cursor = 0;
            }
        }
        return;
    }
    dialog->unk40 = 0;
    for (i = 0; i < dialog->options; i++) {
        if (func_ov020_02260670(&dialog->buttons[i], x, y)) {
            dialog->selection = i;
            dialog->cursor = 1;
            if (func_ov020_0225d424(dialog, dialog->index)) {
                if (Touch_IsHeld()) {
                    dialog->buttons[i].highlight = 1;
                    return;
                }
                if (func_020064b8()) {
                    func_ov020_02260514(&dialog->buttons[i]);
                }
                return;
            }
        }
    }
}
