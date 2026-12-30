#include "game/main_shared.h"
#include "game/ov020_dialog.h"
#include "game/ov020_shared.h"

typedef struct SoundEntry SoundEntry;

extern int func_ov020_021b9e9c(void);
extern int func_ov020_021b9e2c(void);
extern int func_ov020_022624c0(Ov020Dialog *dialog, int index);
extern int func_ov020_0225f738(Ov020Dialog *dialog, int index);
extern void func_ov020_0226282c(Ov020DialogButton *button);
extern void func_ov020_0225e61c(Ov020Dialog *dialog, int mode);
extern void func_ov020_0225f06c(void *dialog, int index);
extern void func_ov020_0226a898(Ov020_022834ac *menu, int index);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0225d5e4(Ov020Dialog *dialog) {
    int count;

    if (data_02094c60.unk44 & 1) {
        switch (dialog->cursor) {
        case 0:
            if (func_ov020_021b9e9c() > 1) {
                dialog->selection = (func_ov020_022624c0(dialog, dialog->index) > 0) + 1;
                if (!func_ov020_0225f738(dialog, dialog->index)) {
                    return;
                }
                func_ov020_0226282c(&dialog->buttons[dialog->selection]);
                return;
            }
            func_ov020_0226282c(&dialog->buttons[dialog->selection]);
            return;
        case 1:
            if (dialog->selection < 0) {
                return;
            }
            if (!func_ov020_0225f738(dialog, dialog->index)) {
                return;
            }
            func_ov020_0226282c(&dialog->buttons[dialog->selection]);
            return;
        default:
            func_ov020_0225e61c(dialog, dialog->cursor - 2);
            dialog->cursor = 0;
            Sound_PlayEffect(0x3a, -1, 0, 1);
            return;
        }
    }
    if (data_02094c60.unk44 & 2) {
        if (dialog->cancel < 0) {
            return;
        }
        dialog->selection = dialog->cancel;
        func_ov020_0226282c(&dialog->buttons[dialog->selection]);
        return;
    }
    if (data_02094c60.unk44 & 0x400) {
        func_ov020_0226a898(&data_ov020_022834ac, 0);
        data_ov020_02282ac8.unkA8 = 2;
        return;
    }
    if (data_02094c60.unk44 & 4) {
        func_ov020_0225e61c(dialog, (dialog->sort + 1) % 8);
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (data_02094c60.unk46 & 0x20) {
        switch (dialog->cursor) {
        case 0:
            if (--dialog->index < 0) {
                dialog->index = func_ov020_021b9e2c() - 1;
            }
            func_ov020_0225f06c(dialog, dialog->index);
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        case 1:
            if (func_ov020_021b9e9c() <= 1) {
                return;
            }
            dialog->selection = !dialog->selection;
            if (dialog->selection == 1) {
                if (func_ov020_022624c0(dialog, dialog->index) > 0) {
                    dialog->selection = 2;
                }
            }
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        default:
            if (--dialog->cursor < 2) {
                dialog->cursor = 9;
            }
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        }
    }
    if (data_02094c60.unk46 & 0x10) {
        switch (dialog->cursor) {
        case 0:
            count = func_ov020_021b9e2c();
            if (++dialog->index >= count) {
                dialog->index = 0;
            }
            func_ov020_0225f06c(dialog, dialog->index);
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        case 1:
            if (func_ov020_021b9e9c() <= 1) {
                return;
            }
            dialog->selection = !dialog->selection;
            if (dialog->selection == 1) {
                if (func_ov020_022624c0(dialog, dialog->index) > 0) {
                    dialog->selection = 2;
                }
            }
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        default:
            if (++dialog->cursor > 9) {
                dialog->cursor = 2;
            }
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        }
    }
    if (data_02094c60.unk46 & 0x40) {
        switch (dialog->cursor) {
        case 0:
            dialog->cursor = 2;
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        case 1:
            dialog->cursor = 0;
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        }
        return;
    }
    if (data_02094c60.unk46 & 0x80) {
        switch (dialog->cursor) {
        case 0:
            dialog->cursor = 1;
            if (func_ov020_021b9e9c() > 1) {
                dialog->selection = (func_ov020_022624c0(dialog, dialog->index) > 0) + 1;
            }
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        case 1:
            return;
        default:
            dialog->cursor = 0;
            Sound_PlayEffect(0x38, -1, 0, 3);
            return;
        }
    }
}
