#include "../game/ov020_list.h"
#include "../game/ov020_list_entries.h"

int func_ov020_021b7d9c(void) {
    return gOv020_CardListAreas[gOv020_CardList.chosen] & 0x1f;
}
