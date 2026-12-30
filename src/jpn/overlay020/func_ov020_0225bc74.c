#include "../game/scene2d.h"
#include "../game/ov020_position.h"
#include "../game/ov020_dialog.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

extern void func_ov020_0225cae0(Ov020Dialog *dialog, int index);
extern void func_ov020_0225c810(Ov020Dialog *dialog);

extern void Touch_GetPoint(int *x, int *y);
extern int func_ov020_0225c7f8(Ov020Dialog *dialog);
extern int Ov020_HandleSliderTouch(Ov020Slider *slider);
extern int func_ov020_021b7c8c(void);
extern u32 Touch_IsPressed(void);
extern void func_ov020_0225c090(Ov020Dialog *dialog, int arg1);
extern void func_ov020_0225a684(Ov020Point *out, Ov020Dialog *dialog, int index);
extern int func_02006390(void);
extern int func_ov020_021b7cfc(void);
extern void func_ov020_02260280(Ov020DialogButton *button);
extern int func_ov020_022603dc(Ov020DialogButton *button, int x, int y);
extern int func_ov020_0225d19c(Ov020Dialog *dialog, int index);
extern u32 Touch_IsHeld(void);
extern u32 func_02006488(void);

void func_ov020_0225bc74(Ov020Dialog *dialog) {
    int x, y;
    Ov020Point first, point, last;
    int i, visibleCount;

    Touch_GetPoint(&x, &y);
    y -= func_ov020_0225c7f8(dialog);
    if (Ov020_HandleSliderTouch(&dialog->slider)) {
        int index = dialog->slider.shown ? dialog->slider.top : 0;
        if (dialog->unk24 != index) {
            dialog->unk24 = index;
            func_ov020_0225c810(dialog);
        }
        return;
    }
    visibleCount = func_ov020_021b7c8c() > 6 ? 6 : func_ov020_021b7c8c();
    if (y >= 24 && y < 40 && x >= 36 && x < 228) {
        int index = (x - 36) / 24;
        if (Touch_IsPressed()) {
            func_ov020_0225c090(dialog, index);
            dialog->cursor = 0;
            func_0202d528(0x3a, -1, 0, 1);
            return;
        }
    }
    func_ov020_0225a684(&point, dialog, 0);
    first = point;
    if (y >= first.y - 16 && y < first.y + 16) {
        int touchX = x;

        if (touchX < first.x - 16) {
            if (dialog->unk24 > 0) {
                if (--dialog->unk40 <= -16) {
                    dialog->unk40 = -8;
                    func_ov020_0225cae0(dialog, dialog->unk24 - 1);
                    func_0202d528(0x38, -1, 0, 3);
                    dialog->cursor = 0;
                }
            }
            return;
        }
        func_ov020_0225a684(&last, dialog, visibleCount - 1);
        if (touchX < last.x + 16) {
            if ((touchX - (first.x - 20)) % 32 < 8) {
                dialog->invalid = 1;
            } else {
                int index = dialog->unk24 + (touchX - (first.x - 16)) / 32;
                if (dialog->index != index) {
                    func_ov020_0225cae0(dialog, index);
                    func_0202d528(0x38, -1, 0, 3);
                    dialog->cursor = 0;
                } else if (func_02006390()) {
                    int limit = func_ov020_021b7cfc();
                    if (limit > 1) {
                        if (dialog->buttons[1].active) {
                            func_ov020_02260280(&dialog->buttons[1]);
                        } else if (dialog->buttons[2].active) {
                            func_ov020_02260280(&dialog->buttons[2]);
                        }
                    } else if (limit) {
                        func_ov020_02260280(&dialog->buttons[0]);
                    }
                }
                dialog->index = index;
            }
            dialog->unk40 = 0;
            return;
        }
        if (dialog->unk24 + 6 < func_ov020_021b7c8c()) {
            if (++dialog->unk40 >= 16) {
                dialog->unk40 = 8;
                func_ov020_0225cae0(dialog, dialog->unk24 + 6);
                func_0202d528(0x38, -1, 0, 3);
                dialog->cursor = 0;
            }
        }
        return;
    }
    dialog->unk40 = 0;
    for (i = 0; i < dialog->options; i++) {
        if (func_ov020_022603dc(&dialog->buttons[i], x, y)) {
            dialog->selection = i;
            dialog->cursor = 1;
            if (func_ov020_0225d19c(dialog, dialog->index)) {
                if (Touch_IsHeld()) {
                    dialog->buttons[i].highlight = 1;
                    return;
                }
                if (func_02006488()) {
                    func_ov020_02260280(&dialog->buttons[i]);
                }
                return;
            }
        }
    }
}
