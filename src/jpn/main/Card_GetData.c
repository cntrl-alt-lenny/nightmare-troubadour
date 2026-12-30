#include "../game/card_data.h"

CardRecord *Card_GetData(int id) {
    return &gCardData->cards[Card_GetIndex(id)];
}
