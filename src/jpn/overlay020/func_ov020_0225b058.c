#include "../game/scene2d.h"
#include "../game/main_shared.h"
#include "../game/ov020_dialog.h"
#include "../game/ov020_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

extern void func_ov020_0225cae0(Ov020Dialog *dialog, int index);

extern int func_ov020_021b7cfc(void);
extern int func_ov020_021b7c8c(void);
extern int func_ov020_0225ff14(Ov020Dialog *dialog, int index);
extern int func_ov020_0225d19c(Ov020Dialog *dialog, int index);
extern void func_ov020_02260280(Ov020DialogButton *button);
extern void func_ov020_0225c090(Ov020Dialog *dialog, int mode);
extern void func_ov020_02268298(Ov020_022834ac *menu, int index);

void func_ov020_0225b058(Ov020Dialog *dialog) {
    int count;

    if (data_02093340.unk44 & 1) {
        switch (dialog->cursor) {
        case 0:
            if (func_ov020_021b7cfc() > 1) {
                dialog->selection = (func_ov020_0225ff14(dialog, dialog->index) > 0) + 1;
                if (!func_ov020_0225d19c(dialog, dialog->index)) {
                    return;
                }
                func_ov020_02260280(&dialog->buttons[dialog->selection]);
                return;
            }
            func_ov020_02260280(&dialog->buttons[dialog->selection]);
            return;
        case 1:
            if (dialog->selection < 0) {
                return;
            }
            if (!func_ov020_0225d19c(dialog, dialog->index)) {
                return;
            }
            func_ov020_02260280(&dialog->buttons[dialog->selection]);
            return;
        default:
            func_ov020_0225c090(dialog, dialog->cursor - 2);
            dialog->cursor = 0;
            func_0202d528(0x3a, -1, 0, 1);
            return;
        }
    }
    if (data_02093340.unk44 & 2) {
        if (dialog->cancel < 0) {
            return;
        }
        dialog->selection = dialog->cancel;
        func_ov020_02260280(&dialog->buttons[dialog->selection]);
        return;
    }
    if (data_02093340.unk44 & 0x400) {
        func_ov020_02268298(&data_ov020_02280e28, 0);
        data_ov020_02280448.unkA8 = 2;
        return;
    }
    if (data_02093340.unk44 & 4) {
        func_ov020_0225c090(dialog, (dialog->sort + 1) % 8);
        func_0202d528(0x3a, -1, 0, 1);
        return;
    }
    if (data_02093340.unk46 & 0x20) {
        switch (dialog->cursor) {
        case 0:
            if (--dialog->index < 0) {
                dialog->index = func_ov020_021b7c8c() - 1;
            }
            func_ov020_0225cae0(dialog, dialog->index);
            func_0202d528(0x38, -1, 0, 3);
            return;
        case 1:
            if (func_ov020_021b7cfc() <= 1) {
                return;
            }
            dialog->selection = !dialog->selection;
            if (dialog->selection == 1) {
                if (func_ov020_0225ff14(dialog, dialog->index) > 0) {
                    dialog->selection = 2;
                }
            }
            func_0202d528(0x38, -1, 0, 3);
            return;
        default:
            if (--dialog->cursor < 2) {
                dialog->cursor = 9;
            }
            func_0202d528(0x38, -1, 0, 3);
            return;
        }
    }
    if (data_02093340.unk46 & 0x10) {
        switch (dialog->cursor) {
        case 0:
            count = func_ov020_021b7c8c();
            if (++dialog->index >= count) {
                dialog->index = 0;
            }
            func_ov020_0225cae0(dialog, dialog->index);
            func_0202d528(0x38, -1, 0, 3);
            return;
        case 1:
            if (func_ov020_021b7cfc() <= 1) {
                return;
            }
            dialog->selection = !dialog->selection;
            if (dialog->selection == 1) {
                if (func_ov020_0225ff14(dialog, dialog->index) > 0) {
                    dialog->selection = 2;
                }
            }
            func_0202d528(0x38, -1, 0, 3);
            return;
        default:
            if (++dialog->cursor > 9) {
                dialog->cursor = 2;
            }
            func_0202d528(0x38, -1, 0, 3);
            return;
        }
    }
    if (data_02093340.unk46 & 0x40) {
        switch (dialog->cursor) {
        case 0:
            dialog->cursor = 2;
            func_0202d528(0x38, -1, 0, 3);
            return;
        case 1:
            dialog->cursor = 0;
            func_0202d528(0x38, -1, 0, 3);
            return;
        }
        return;
    }
    if (data_02093340.unk46 & 0x80) {
        switch (dialog->cursor) {
        case 0:
            dialog->cursor = 1;
            if (func_ov020_021b7cfc() > 1) {
                dialog->selection = (func_ov020_0225ff14(dialog, dialog->index) > 0) + 1;
            }
            func_0202d528(0x38, -1, 0, 3);
            return;
        case 1:
            return;
        default:
            dialog->cursor = 0;
            func_0202d528(0x38, -1, 0, 3);
            return;
        }
    }
}
