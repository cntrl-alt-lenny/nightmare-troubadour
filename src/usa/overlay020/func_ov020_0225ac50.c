#include "../game/scene2d.h"
#include "../game/ov020_dialog.h"
#include "../game/main_shared.h"
#include "../game/ov000_object.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_0225cd68(Ov020Dialog *dialog, int index);
extern void func_ov020_0225ef44(Ov020Dialog *d, int mode, char *text, u32 arg);

extern void func_02007244(void *buffer);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void func_ov020_02261a44(int bonus);
extern void func_ov020_02260440(Ov020DialogButton *button);
extern int func_ov020_0225c928(Ov020Dialog *dialog);
extern int func_ov020_0225c904(Ov020Dialog *dialog);
extern u16 func_ov020_02238d58(void);
extern int func_ov020_0221f7c4(void);
extern int func_ov020_0225c9e8(Ov020Dialog *dialog);
extern u32 Touch_IsHeld(void);
extern u32 func_020064b8(void);
extern void func_ov020_0225bad0(Ov020Dialog *dialog);
extern void func_ov020_0225b794(Ov020Dialog *dialog);
extern void func_ov020_0225d5d8(Ov020Rewards *rewards);
extern void func_ov020_0225aa0c(Ov020Dialog *dialog);
extern int func_ov020_022601a8(Ov020Dialog *dialog, int index);
extern void Ov020_RemoveListSelection(int removedOrder);
extern int func_ov020_021b7dfc(void);
extern void Ov020_SetListSelectionOrder(int index, int order);

static inline int GetVisiblePlanes(void) {
    return (REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void SetVisiblePlanes(int planes) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (planes << 8);
}

static inline int GetVisibleWindows(void) {
    return (REG_DB_DISPCNT & 0xe000) >> 13;
}

static inline void SetVisibleWindows(int windows) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0xe000) | (windows << 13);
}

static inline void SetWindowOutside(int planes, int effect) {
    u32 value = (REG_DB_WINOUT & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_DB_WINOUT = value;
}

static inline void FreeBlock(void *block) {
    func_02007244(block);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, block);
}

static inline int IsActive(void) {
    return data_ov020_022806e8.unkAC > 0;
}

static inline int IsButtonChosen(Ov020Dialog *dialog, int i) {
    int chosen = 0;

    if (dialog->buttons[i].active && dialog->buttons[i].pressTicks) {
        chosen = 1;
    }
    return chosen;
}

static inline int IsButtonBusy(Ov020Dialog *dialog, int i) {
    if (dialog->buttons[i].active && dialog->buttons[i].pressTicks && dialog->buttons[i].pressTicks < 16) {
        return 1;
    }
    return 0;
}

void func_ov020_0225ac50(Ov020Dialog *dialog) {
    int j;
    int i;
    int order;

    if (dialog->active == 0) {
        return;
    }
    dialog->invalid = 0;
    if (dialog->unk38 != 0 && dialog->fade == 0) {
        SetVisiblePlanes(GetVisiblePlanes() & ~0xc);
        SetWindowOutside(0x1f, 1);
        SetVisibleWindows(GetVisibleWindows() & ~2);
        data_ov020_022806e8.unkA8 = 0;
        dialog->active = 0;
        if (dialog->unk60) {
            FreeBlock(dialog->unk60);
            dialog->unk60 = 0;
        }
        if (dialog->entries) {
            FreeBlock(dialog->entries);
            dialog->entries = 0;
        }
        if (dialog->mode == 13) {
            func_ov020_0225ef44(dialog, 0x20, 0, dialog->unk8);
            return;
        }
        if (dialog->mode == 11) {
            for (i = 0; i < dialog->count; i++) {
                func_ov020_02261a44(dialog->unk84[i] - 3);
            }
        }
        return;
    }
    for (j = 0; j < dialog->options; j++) {
        func_ov020_02260440(&dialog->buttons[j]);
    }
    if (dialog->unk38 != 0) {
        dialog->fade -= dialog->fade > 0 ? 1 : 0;
    } else if (func_ov020_0225c928(dialog)) {
        if (dialog->mode == 11) {
            dialog->fade += dialog->fade < 12 ? 1 : 0;
        } else {
            dialog->fade += dialog->fade < 16 ? 1 : 0;
        }
        if (func_ov020_0225c904(dialog)) {
            data_ov020_022806e8.unkA8 = 2;
        }
    } else {
        dialog->fade -= dialog->fade > 4 ? 1 : 0;
        data_ov020_022806e8.unkA8 = 0;
    }
    switch (dialog->mode) {
    case 12:
        if (func_ov020_02238d58()) {
            return;
        }
        func_ov020_0225ff60(dialog);
        return;
    case 32:
        if (func_ov020_0221f7c4()) {
            return;
        }
        func_ov020_0225ff60(dialog);
        return;
    }
    switch (IsActive()) {
    case 0:
        if (func_ov020_0225c9e8(dialog) && (Touch_IsHeld() || func_020064b8())) {
            data_ov020_022806e8.unkA8 = 2;
            func_ov020_0225bad0(dialog);
        } else if (data_ov020_022806e8.unkA8 == 2) {
            func_ov020_0225b794(dialog);
        }
        break;
    }
    switch (dialog->mode) {
    case 11:
        func_ov020_0225d5d8(&dialog->rewards);
    case 0:
    case 1:
    case 2:
    case 4:
    case 7:
    case 8:
    case 13:
        for (i = 0; i < dialog->options; i++) {
            if (IsButtonChosen(dialog, i)) {
                if (IsButtonBusy(dialog, i)) {
                    return;
                }
                data_ov020_0227fc6c.dialogResult = dialog->buttons[i].unk1c;
                func_ov020_0225ff60(dialog);
                return;
            }
        }
        break;
    case 3:
    case 5:
    case 6:
    case 9:
    case 10:
        for (i = 0; i < dialog->options; i++) {
            if (IsButtonChosen(dialog, i)) {
                if (IsButtonBusy(dialog, i)) {
                    return;
                }
                switch (i) {
                case 0:
                    dialog->index = (dialog->index + dialog->count - 1) % dialog->count;
                    func_ov020_0225cd68(dialog, dialog->index);
                    return;
                case 1:
                    func_ov020_0225aa0c(dialog);
                    return;
                case 2:
                    dialog->index = (dialog->index + 1) % dialog->count;
                    func_ov020_0225cd68(dialog, dialog->index);
                    return;
                }
                return;
            }
        }
        break;
    }
    if (dialog->mode >= 0) {
        return;
    }
    for (i = 0; i < dialog->options; i++) {
        if (IsButtonChosen(dialog, i)) {
            if (IsButtonBusy(dialog, i)) {
                return;
            }
            switch (i) {
            case 0:
                func_ov020_0225aa0c(dialog);
                return;
            case 1:
            case 2:
                order = func_ov020_022601a8(dialog, dialog->index);
                dialog->cursor = 0;
                if (order != 0) {
                    Ov020_RemoveListSelection(order);
                    dialog->total--;
                } else if (dialog->total < func_ov020_021b7dfc()) {
                    int entry = dialog->entries[dialog->index];

                    dialog->total++;
                    Ov020_SetListSelectionOrder(entry, dialog->total);
                    if (dialog->total == func_ov020_021b7dfc()) {
                        dialog->selection = 0;
                        dialog->cursor = 1;
                    }
                }
                func_ov020_0225cd68(dialog, dialog->index);
                return;
            }
            return;
        }
    }
}
