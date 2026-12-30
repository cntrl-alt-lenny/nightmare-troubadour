#include "game/ov020_dialog.h"

extern int func_ov020_021b9da4(int index);

int func_ov020_02262574(Ov020Dialog *dialog, int index) {
    switch (-dialog->mode) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        return dialog->unk60[index];
    }
    return func_ov020_021b9da4(dialog->entries[index]);
}
