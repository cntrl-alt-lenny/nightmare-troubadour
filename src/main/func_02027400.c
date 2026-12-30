#include "game/card_data.h"
extern u8 data_020976ac[];

int func_02027400(int cardId, int bit) {
    return data_020976ac[Card_GetIndex(cardId)] & ((1u << bit) << 4);
}
