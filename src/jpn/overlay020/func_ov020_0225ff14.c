#include "../game/ov020_dialog.h"

extern int Ov020_GetListSelectionOrder(int index);

int func_ov020_0225ff14(Ov020Dialog *dialog, int index) {
    return Ov020_GetListSelectionOrder(dialog->entries[index]);
}
