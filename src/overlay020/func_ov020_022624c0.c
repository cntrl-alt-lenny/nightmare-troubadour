#include "game/ov020_dialog.h"

extern int Ov020_GetListSelectionOrder(int index);

int func_ov020_022624c0(Ov020Dialog *dialog, int index) {
    return Ov020_GetListSelectionOrder(dialog->entries[index]);
}
