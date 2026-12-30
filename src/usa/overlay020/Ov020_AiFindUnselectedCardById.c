#include "../game/ov020_list_entries.h"
#include "../game/ov020_list.h"
#include "../game/ov020_ai_targets.h"

int Ov020_AiFindUnselectedCardById(int cardId) {
    unsigned index;

    for (index = 0; index < CARD_LIST.count; index++) {
        if (Ov020_AiIsListCardSelected(index) == 0) {
            if (cardId == (int)LIST_CARDS[index].id) {
                return index;
            }
        }
    }
    return -1;
}
