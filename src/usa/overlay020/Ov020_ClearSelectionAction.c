#include "../game/ov020_turn_view.h"

void Ov020_ClearSelectionAction(void) {
    data_ov020_0227fc6c.selectionKind = 0;
    data_ov020_0227fc6c.selectedAction = 0;
}
