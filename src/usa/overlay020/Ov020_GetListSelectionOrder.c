#include "../game/ov020_list_entries.h"
#include "../game/ov020_list_actions.h"

int Ov020_GetListSelectionOrder(int index) {
    return (int)LIST_AREAS[index] >> 8;
}
