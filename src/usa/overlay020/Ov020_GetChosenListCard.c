#include "../game/ov020_list_entries.h"
#include "../game/ov020_list.h"
#include "../game/ov020_list_actions.h"

Ov020CardWord *Ov020_GetChosenListCard(void) {
    return &LIST_CARDS[CARD_LIST.chosen];
}
