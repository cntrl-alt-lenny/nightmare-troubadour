#include "game/ov020_list_entries.h"
#include "game/ov020_list.h"
#include "game/ov020_list_actions.h"

Ov020CardWord *Ov020_GetListCard(int index) {
    return &LIST_CARDS[index];
}
