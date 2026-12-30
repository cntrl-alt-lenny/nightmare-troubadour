#include "../game/ov020_dialog.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_0225ffc8(Ov020Dialog *dialog, int index);
extern int func_ov020_021b7cfc(void);
extern void Ov020_SetListSelectionOrder(int index, int order);
extern void Ov020_SetChosenListIndex(int index);

void func_ov020_0225a784(Ov020Dialog *dialog) {
    int kind;
    int entry;

    switch (dialog->mode) {
    case 6:
        if ((u16)dialog->unk8 > 1) {
            if (dialog->total == 0) {
                dialog->total = dialog->index + 1;
            } else {
                data_ov020_0227f9cc.dialogResult = (1 << dialog->index) | (1 << (dialog->total - 1));
                func_ov020_0225fccc(dialog);
            }
        } else {
            data_ov020_0227f9cc.dialogResult = 1 << dialog->index;
            func_ov020_0225fccc(dialog);
        }
        break;
    case 9:
        if (dialog->unk8 > 1) {
            if (dialog->total == 0) {
                dialog->total = dialog->index + 1;
            } else {
                data_ov020_0227f9cc.dialogResult = (1 << (dialog->index + 1)) | (1 << dialog->total);
                func_ov020_0225fccc(dialog);
            }
        } else {
            data_ov020_0227f9cc.dialogResult = 1 << (dialog->index + 1);
            func_ov020_0225fccc(dialog);
        }
        break;
    case 10:
        data_ov020_0227f9cc.dialogResult = dialog->index + 1;
        func_ov020_0225fccc(dialog);
        break;
    default:
        data_ov020_0227f9cc.dialogResult = dialog->index;
        func_ov020_0225fccc(dialog);
        break;
    }
    if (dialog->mode >= 0) {
        return;
    }
    kind = -dialog->mode;
    if (kind <= 5) {
        func_ov020_0225fccc(dialog);
        return;
    }
    if (kind >= 0x4a) {
        data_ov020_0227f9cc.dialogResult = func_ov020_0225ffc8(dialog, dialog->index);
        func_ov020_0225fccc(dialog);
        return;
    }
    if (kind > 6 && kind < 0x48) {
        if (func_ov020_021b7cfc() == 1) {
            entry = dialog->entries[dialog->index];
            dialog->total++;
            Ov020_SetListSelectionOrder(entry, dialog->total);
        }
        data_ov020_0227f9cc.dialogResult = dialog->total;
        func_ov020_0225fccc(dialog);
        return;
    }
    if (kind >= 6) {
        entry = dialog->entries[dialog->index];
        data_ov020_0227f9cc.dialogResult = entry;
        Ov020_SetChosenListIndex(entry);
        dialog->total++;
        Ov020_SetListSelectionOrder(entry, dialog->total);
        func_ov020_0225fccc(dialog);
    }
}
