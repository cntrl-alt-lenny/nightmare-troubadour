#include "../game/ov020_list_entries.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_list.h"
#include "../game/ov020_ai_targets.h"

int Ov020_AiPickRandomListCardExceptId(u32 excludedId) {
    u32 index;
    u32 count = 0;

    for (index = 0; index < CARD_LIST.count; index++) {
        if (Ov020_AiIsListCardSelected(index) == 0) {
            if (excludedId != LIST_CARDS[index].id) {
                count++;
            }
        }
    }
    if (count == 0) {
        for (index = 0; index < CARD_LIST.count; index++) {
            if (Ov020_AiIsListCardSelected(index) == 0) {
                return index;
            }
        }
    } else {
        u32 pick = Ov020_Random(count);
        for (index = 0; index < CARD_LIST.count; index++) {
            if (Ov020_AiIsListCardSelected(index) == 0) {
                if (excludedId != LIST_CARDS[index].id) {
                    if (pick-- == 0) {
                        return index;
                    }
                }
            }
        }
    }
    return -1;
}
