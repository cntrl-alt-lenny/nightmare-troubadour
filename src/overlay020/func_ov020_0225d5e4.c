typedef unsigned short u16;
typedef unsigned int u32;

typedef struct DialogButton {
    int active;
    int unk4;
    int label;
    int x;
    int y;
    int tiles;
    int unk18;
    int unk1c;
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
    int sort;
    char pad58[0x12c];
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

extern int func_ov020_021b9e9c(void);
extern int func_ov020_021b9e2c(void);
extern int func_ov020_022624c0(Dialog *dialog, int index);
extern int func_ov020_0225f738(Dialog *dialog, int index);
extern void func_ov020_0226282c(DialogButton *button);
extern void func_ov020_0225e61c(Dialog *dialog, int mode);
extern void func_ov020_0225f06c(void *dialog, int index);
extern void func_ov020_0226a898(Unk_022834ac *menu, int index);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0225d5e4(Dialog *dialog) {
    int count;

    if (data_02094c60.pressed & 1) {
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
    if (data_02094c60.pressed & 2) {
        if (dialog->cancel < 0) {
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
    if (data_02094c60.pressed & 4) {
        func_ov020_0225e61c(dialog, (dialog->sort + 1) % 8);
        Sound_PlayEffect(0x3a, -1, 0, 1);
        return;
    }
    if (data_02094c60.repeated & 0x20) {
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
    if (data_02094c60.repeated & 0x10) {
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
    if (data_02094c60.repeated & 0x40) {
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
    if (data_02094c60.repeated & 0x80) {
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
