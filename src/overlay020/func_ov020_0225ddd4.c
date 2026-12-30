typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x18];
} DialogButton;

typedef struct {
    int unk0;
    int unk4;
    char pad8[8];
    int unk10;
    int unk14;
    char pad18[4];
    int unk1c;
    int unk20;
    char pad24[4];
    int unk28;
    char pad2c[8];
    int unk34;
    char pad38[0x14c];
    int unk184;
    DialogButton unk188[1];
} Dialog;

typedef struct {
    int v[2];
} RowPositions;

typedef struct SoundEntry SoundEntry;

extern const RowPositions data_ov020_0227e808;

extern void func_ov020_0225e200(Dialog *dialog);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov020_0225ed84(Dialog *dialog);
extern u32 Touch_IsPressed(void);
extern void func_ov020_0225f06c(void *dialog, int index);
extern int func_ov020_02262988(DialogButton *button, int x, int y);
extern int func_ov020_0225f738(Dialog *dialog, int index);
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void func_ov020_0226282c(DialogButton *button);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0225ddd4(Dialog *dialog) {
    int x, y;
    int oldIndex, oldSelection;
    int i, spacing;
    int j;

    if (dialog->unk4 < 0) {
        func_ov020_0225e200(dialog);
        return;
    }
    oldIndex = dialog->unk1c;
    oldSelection = dialog->unk10;
    Touch_GetPoint(&x, &y);
    y -= func_ov020_0225ed84(dialog);
    switch (dialog->unk4) {
    case 3:
        if (Touch_IsPressed() && y >= dialog->unk28 * 8 && y < dialog->unk28 * 8 + 16) {
            int left;

            spacing = dialog->unk20 < 4 ? 64 : 42;
            left = spacing * dialog->unk1c + 32;
            if (x >= left && x < left + 64) {
                break;
            }
            for (i = dialog->unk1c + 1; i < dialog->unk20; i++) {
                int left = i * spacing + 32;
                if (x >= left && x < left + 64) {
                    func_ov020_0225f06c(dialog, i);
                    dialog->unk1c = i;
                    break;
                }
            }
            for (i = dialog->unk1c - 1; i >= 0; i--) {
                int left = i * spacing + 32;
                if (x >= left && x < left + 64) {
                    func_ov020_0225f06c(dialog, i);
                    dialog->unk1c = i;
                    break;
                }
            }
        }
        break;
    case 5: {
        int top = dialog->unk28 * 8;
        if (y >= top && y < top + 32) {
            if (x >= 48 && x < 208 && (x - 48) % 16 != 0 && (y - top) % 16 != 0) {
                i = (y - top) / 16 * 10 + (x - 48) / 16;
                if (dialog->unk1c != i) {
                    func_ov020_0225f06c(dialog, i);
                }
                dialog->unk1c = i;
            } else {
                dialog->unk14 = 1;
            }
        }
        break;
    }
    case 6:
    case 9:
        if (y >= dialog->unk28 * 8 && y < dialog->unk28 * 8 + 16) {
            if (x >= 52 && x < 196 && (x - 52) % 24 < 20) {
                i = (x - 52) / 24;
                if (dialog->unk1c != i) {
                    func_ov020_0225f06c(dialog, i);
                }
                dialog->unk1c = i;
            } else {
                dialog->unk14 = 1;
            }
        }
        break;
    case 11: {
        RowPositions positions = data_ov020_0227e808;
        for (i = 0; i < 2; i++) {
            if (y >= positions.v[i] && y < positions.v[i] + 16) {
                dialog->unk1c = i + 1;
                oldIndex = dialog->unk1c;
            }
        }
        break;
    }
    }
    for (j = 0; j < dialog->unk184; j++) {
        if (func_ov020_02262988(&dialog->unk188[j], x, y)) {
            if (dialog->unk34 == 0) {
                dialog->unk10 = j;
            } else if (j == dialog->unk10 && func_ov020_0225f738(dialog, dialog->unk1c) == 0) {
                continue;
            }
            if (Touch_IsHeld()) {
                dialog->unk188[j].unk4 = 1;
                break;
            }
            if (func_02006590()) {
                func_ov020_0226282c(&dialog->unk188[j]);
            }
            break;
        }
    }
    if (oldIndex == dialog->unk1c && oldSelection == dialog->unk10) {
        return;
    }
    if (dialog->unk4 == 3) {
        Sound_PlayEffect(0x4c, -1, 0, 3);
    } else {
        Sound_PlayEffect(0x38, -1, 0, 3);
    }
}
