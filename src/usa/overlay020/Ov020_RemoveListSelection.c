#include "../game/ov020_list.h"
#include "../game/ov020_list_actions.h"

void Ov020_RemoveListSelection(int removedOrder) {
    int i;

    for (i = 0; i < CARD_LIST.count; i++) {
        int order = Ov020_GetListSelectionOrder(i);
        if (order == removedOrder) {
            Ov020_SetListSelectionOrder(i, 0);
        } else if (order > removedOrder) {
            Ov020_SetListSelectionOrder(i, order - 1);
        }
    }
}
