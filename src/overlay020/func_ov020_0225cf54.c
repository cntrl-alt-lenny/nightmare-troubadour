#include "game/ov000_object.h"

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_WINOUT (*(volatile u16 *)0x0400104a)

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
    int unk8;
    char padc[4];
    int selection;
    int unk14;
    char pad18[4];
    int index;
    int count;
    char pad24[0xc];
    int unk30;
    char pad34[4];
    int unk38;
    int unk3c;
    char pad40[0x10];
    int unk50;
    char pad54[4];
    int *unk58;
    char pad5c[4];
    int *unk60;
    char pad64[0x20];
    u16 unk84[128];
    int options;
    DialogButton buttons[3];
} Dialog;

typedef struct {
    char pad0[0xa8];
    int unka8;
    int unkac;
} Unk_02282ac8;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    char pad0[0xa04];
    int unka04;
} Unk_0228204c;

extern Unk_02282ac8 data_ov020_02282ac8;
extern HeapInfo data_02096f64;
extern Unk_0228204c data_ov020_0228204c;

extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void func_ov020_02261258(void *dialog, int mode, const char *text, int arg3);
extern void func_ov020_02263d5c(int bonus);
extern void func_ov020_02262758(DialogButton *button);
extern int func_ov020_0225ec2c(Dialog *dialog);
extern int func_ov020_0225ec08(Dialog *dialog);
extern u16 func_ov020_0223aeb8(void);
extern void func_ov020_02262278(Dialog *dialog);
extern int func_ov020_02221924(void);
extern int func_ov020_0225ecec(Dialog *dialog);
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void func_ov020_0225ddd4(Dialog *dialog);
extern void func_ov020_0225da98(Dialog *dialog);
extern void func_ov020_0225f8ec(Dialog *dialog);
extern void func_ov020_0225f06c(void *dialog, int index);
extern void func_ov020_0225cd10(Dialog *dialog);
extern int func_ov020_022624c0(Dialog *dialog, int index);
extern void Ov020_RemoveListSelection(int removedOrder);
extern int func_ov020_021b9e9c(void);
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
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

static inline int IsActive(void) {
    return data_ov020_02282ac8.unkac > 0;
}

static inline int IsButtonChosen(Dialog *dialog, int i) {
    int chosen = 0;

    if (dialog->buttons[i].active && dialog->buttons[i].unk18) {
        chosen = 1;
    }
    return chosen;
}

static inline int IsButtonBusy(Dialog *dialog, int i) {
    if (dialog->buttons[i].active && dialog->buttons[i].unk18 && dialog->buttons[i].unk18 < 16) {
        return 1;
    }
    return 0;
}

void func_ov020_0225cf54(Dialog *dialog) {
    int j;
    int i;
    int order;

    if (dialog->unk0 == 0) {
        return;
    }
    dialog->unk14 = 0;
    if (dialog->unk38 != 0 && dialog->unk30 == 0) {
        SetVisiblePlanes(GetVisiblePlanes() & ~0xc);
        SetWindowOutside(0x1f, 1);
        SetVisibleWindows(GetVisibleWindows() & ~2);
        data_ov020_02282ac8.unka8 = 0;
        dialog->unk0 = 0;
        if (dialog->unk60) {
            FreeBlock(dialog->unk60);
            dialog->unk60 = 0;
        }
        if (dialog->unk58) {
            FreeBlock(dialog->unk58);
            dialog->unk58 = 0;
        }
        if (dialog->mode == 13) {
            func_ov020_02261258(dialog, 0x20, 0, dialog->unk8);
            return;
        }
        if (dialog->mode == 11) {
            for (i = 0; i < dialog->count; i++) {
                func_ov020_02263d5c(dialog->unk84[i] - 3);
            }
        }
        return;
    }
    for (j = 0; j < dialog->options; j++) {
        func_ov020_02262758(&dialog->buttons[j]);
    }
    if (dialog->unk38 != 0) {
        dialog->unk30 -= dialog->unk30 > 0 ? 1 : 0;
    } else if (func_ov020_0225ec2c(dialog)) {
        if (dialog->mode == 11) {
            dialog->unk30 += dialog->unk30 < 12 ? 1 : 0;
        } else {
            dialog->unk30 += dialog->unk30 < 16 ? 1 : 0;
        }
        if (func_ov020_0225ec08(dialog)) {
            data_ov020_02282ac8.unka8 = 2;
        }
    } else {
        dialog->unk30 -= dialog->unk30 > 4 ? 1 : 0;
        data_ov020_02282ac8.unka8 = 0;
    }
    switch (dialog->mode) {
    case 12:
        if (func_ov020_0223aeb8()) {
            return;
        }
        func_ov020_02262278(dialog);
        return;
    case 32:
        if (func_ov020_02221924()) {
            return;
        }
        func_ov020_02262278(dialog);
        return;
    }
    switch (IsActive()) {
    case 0:
        if (func_ov020_0225ecec(dialog) && (Touch_IsHeld() || func_02006590())) {
            data_ov020_02282ac8.unka8 = 2;
            func_ov020_0225ddd4(dialog);
        } else if (data_ov020_02282ac8.unka8 == 2) {
            func_ov020_0225da98(dialog);
        }
        break;
    }
    switch (dialog->mode) {
    case 11:
        func_ov020_0225f8ec(dialog);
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
                data_ov020_0228204c.unka04 = dialog->buttons[i].unk1c;
                func_ov020_02262278(dialog);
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
                    func_ov020_0225f06c(dialog, dialog->index);
                    return;
                case 1:
                    func_ov020_0225cd10(dialog);
                    return;
                case 2:
                    dialog->index = (dialog->index + 1) % dialog->count;
                    func_ov020_0225f06c(dialog, dialog->index);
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
                func_ov020_0225cd10(dialog);
                return;
            case 1:
            case 2:
                order = func_ov020_022624c0(dialog, dialog->index);
                dialog->unk50 = 0;
                if (order != 0) {
                    Ov020_RemoveListSelection(order);
                    dialog->unk3c--;
                } else if (dialog->unk3c < func_ov020_021b9e9c()) {
                    int entry = dialog->unk58[dialog->index];

                    dialog->unk3c++;
                    Ov020_SetListSelectionOrder(entry, dialog->unk3c);
                    if (dialog->unk3c == func_ov020_021b9e9c()) {
                        dialog->selection = 0;
                        dialog->unk50 = 1;
                    }
                }
                func_ov020_0225f06c(dialog, dialog->index);
                return;
            }
            return;
        }
    }
}
