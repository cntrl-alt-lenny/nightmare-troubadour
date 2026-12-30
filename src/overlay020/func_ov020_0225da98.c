typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DialogButton {
    char pad0[0x20];
} DialogButton;

typedef struct Dialog {
    int unk0;
    int mode;
    char pad8[8];
    int selection;
    char pad14[4];
    int cancel;
    int index;
    int count;
    char pad24[0x10];
    int unk34;
    char pad38[0x18];
    int cursor;
    char pad54[0x130];
    int options;
    DialogButton buttons[3];
} Dialog;

typedef struct Unk02094c60 {
    char pad0[0x42];
    u16 held;
    u16 pressed;
    u16 repeated;
} Unk02094c60;

typedef struct Unk_022834ac Unk_022834ac;

typedef struct Unk_02282ac8 {
    char pad0[0xa8];
    int unka8;
} Unk_02282ac8;

typedef struct SoundEntry SoundEntry;

extern Unk02094c60 data_02094c60;
extern Unk_022834ac data_ov020_022834ac;
extern Unk_02282ac8 data_ov020_02282ac8;

extern void func_ov020_0225d5e4(Dialog *dialog);
extern int func_ov020_0225f738(Dialog *dialog, int index);
extern void func_ov020_0226282c(DialogButton *button);
extern void func_ov020_0226a898(Unk_022834ac *menu, int index);
extern void func_ov020_0225f06c(void *dialog, int index);
extern int func_ov020_021b9e2c(void);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0225da98(Dialog *dialog) {
    int oldIndex, oldSelection;

    if (dialog->mode < 0) {
        func_ov020_0225d5e4(dialog);
        return;
    }
    oldIndex = dialog->index;
    oldSelection = dialog->selection;
    if (data_02094c60.pressed & 1) {
        if (oldSelection < 0) {
            return;
        }
        if (dialog->unk34 && !func_ov020_0225f738(dialog, oldIndex)) {
            return;
        }
        func_ov020_0226282c(&dialog->buttons[dialog->selection]);
        return;
    }
    if (data_02094c60.pressed & 2) {
        if (dialog->cancel < 0) {
            return;
        }
        if (dialog->unk34 && !func_ov020_0225f738(dialog, oldIndex)) {
            return;
        }
        dialog->selection = dialog->cancel;
        func_ov020_0226282c(&dialog->buttons[dialog->selection]);
        return;
    }
    if (data_02094c60.pressed & 0x400) {
        func_ov020_0226a898(&data_ov020_022834ac, 0);
        data_ov020_02282ac8.unka8 = 2;
        return;
    }
    if (data_02094c60.repeated & 0x20) {
        if (dialog->mode < 0) {
            switch (dialog->cursor) {
            case 0:
                if (oldIndex != 0) {
                    dialog->index = oldIndex - 1;
                    func_ov020_0225f06c(dialog, dialog->index);
                }
                break;
            case 1:
                if (oldSelection != 0) {
                    dialog->selection = oldSelection - 1;
                }
                break;
            }
        } else {
            if (dialog->unk34) {
                func_ov020_0226282c(&dialog->buttons[0]);
                return;
            }
            if (oldSelection < 0) {
                dialog->selection = -(dialog->options == 0);
            } else {
                dialog->selection = (oldSelection + dialog->options - 1) % dialog->options;
            }
        }
    } else if (data_02094c60.repeated & 0x10) {
        if (dialog->mode < 0) {
            switch (dialog->cursor) {
            case 0:
                if (dialog->index < func_ov020_021b9e2c() - 1) {
                    dialog->index++;
                    func_ov020_0225f06c(dialog, dialog->index);
                }
                break;
            case 1:
                if (oldSelection < dialog->options) {
                    dialog->selection = oldSelection + 1;
                }
                break;
            }
        } else {
            if (dialog->unk34) {
                func_ov020_0226282c(&dialog->buttons[2]);
                return;
            }
            if (oldSelection < 0) {
                dialog->selection = -(dialog->options == 0);
            } else {
                dialog->selection = (oldSelection + 1) % dialog->options;
            }
        }
    } else if (dialog->mode == 5) {
        if (data_02094c60.repeated & 0xc0) {
            dialog->index = (oldIndex + dialog->count / 2) % dialog->count;
            func_ov020_0225f06c(dialog, dialog->index);
        }
    } else if (dialog->mode == 11) {
        if (data_02094c60.held & 0x40) {
            dialog->index = 1;
            oldIndex = dialog->index;
        }
        if (data_02094c60.held & 0x80) {
            dialog->index = 2;
            oldIndex = dialog->index;
        }
    }
    if (oldIndex != dialog->index || oldSelection != dialog->selection) {
        if (dialog->mode == 3) {
            Sound_PlayEffect(0x4c, -1, 0, 3);
        } else {
            Sound_PlayEffect(0x38, -1, 0, 3);
        }
    }
}
