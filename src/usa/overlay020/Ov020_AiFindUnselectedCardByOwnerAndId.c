#include "../game/ov020_list_entries.h"
#include "../game/ov020_list.h"
#include "../game/ov020_ai_targets.h"

int Ov020_AiFindUnselectedCardByOwnerAndId(u32 owner, u32 cardId) {
    u32 index;

    for (index = 0; index < CARD_LIST.count; index++) {
        if (Ov020_AiIsListCardSelected(index) == 0 && cardId == LIST_CARDS[index].id &&
                owner == LIST_CARDS[index].player) {
            return index;
        }
    }
    return -1;
}
