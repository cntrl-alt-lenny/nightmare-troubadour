#include "game/ov020_turn_view.h"

typedef struct {
    char pad0[0x4];
    int unk4;
    u32 unk8;
    char padc[0x10];
    int unk1c;
    char pad20[0x1c];
    int unk3c;
    char pad40[0x18];
    int *unk58;
} Ov020Dialog;

extern void func_ov020_02262278(Ov020Dialog *dialog);
extern int func_ov020_02262574(Ov020Dialog *dialog, int index);
extern int func_ov020_021b9e9c(void);
extern void Ov020_SetListSelectionOrder(int index, int order);
extern void Ov020_SetChosenListIndex(int index);

void func_ov020_0225cd10(Ov020Dialog *dialog) {
    int kind;
    int entry;

    switch (dialog->unk4) {
    case 6:
        if ((u16)dialog->unk8 > 1) {
            if (dialog->unk3c == 0) {
                dialog->unk3c = dialog->unk1c + 1;
            } else {
                data_ov020_0228204c.dialogResult = (1 << dialog->unk1c) | (1 << (dialog->unk3c - 1));
                func_ov020_02262278(dialog);
            }
        } else {
            data_ov020_0228204c.dialogResult = 1 << dialog->unk1c;
            func_ov020_02262278(dialog);
        }
        break;
    case 9:
        if (dialog->unk8 > 1) {
            if (dialog->unk3c == 0) {
                dialog->unk3c = dialog->unk1c + 1;
            } else {
                data_ov020_0228204c.dialogResult = (1 << (dialog->unk1c + 1)) | (1 << dialog->unk3c);
                func_ov020_02262278(dialog);
            }
        } else {
            data_ov020_0228204c.dialogResult = 1 << (dialog->unk1c + 1);
            func_ov020_02262278(dialog);
        }
        break;
    case 10:
        data_ov020_0228204c.dialogResult = dialog->unk1c + 1;
        func_ov020_02262278(dialog);
        break;
    default:
        data_ov020_0228204c.dialogResult = dialog->unk1c;
        func_ov020_02262278(dialog);
        break;
    }
    if (dialog->unk4 >= 0) {
        return;
    }
    kind = -dialog->unk4;
    if (kind <= 5) {
        func_ov020_02262278(dialog);
        return;
    }
    if (kind >= 0x4a) {
        data_ov020_0228204c.dialogResult = func_ov020_02262574(dialog, dialog->unk1c);
        func_ov020_02262278(dialog);
        return;
    }
    if (kind > 6 && kind < 0x48) {
        if (func_ov020_021b9e9c() == 1) {
            entry = dialog->unk58[dialog->unk1c];
            dialog->unk3c++;
            Ov020_SetListSelectionOrder(entry, dialog->unk3c);
        }
        data_ov020_0228204c.dialogResult = dialog->unk3c;
        func_ov020_02262278(dialog);
        return;
    }
    if (kind >= 6) {
        entry = dialog->unk58[dialog->unk1c];
        data_ov020_0228204c.dialogResult = entry;
        Ov020_SetChosenListIndex(entry);
        dialog->unk3c++;
        Ov020_SetListSelectionOrder(entry, dialog->unk3c);
        func_ov020_02262278(dialog);
    }
}
