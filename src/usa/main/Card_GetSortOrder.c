#include "../game/card_stats.h"
#include "../game/card_data.h"

u16 Card_GetSortOrder(int id) {
    return gCardData->sortOrder[Card_GetIndex(id)];
}
