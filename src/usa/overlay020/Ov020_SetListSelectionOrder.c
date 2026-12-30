#include "../game/ov020_list_entries.h"

void Ov020_SetListSelectionOrder(int index, int order) {
    if (index < 0x80) {
        gOv020_CardListAreas[index] = (gOv020_CardListAreas[index] & 0x1f) + (order << 8);
    }
}
