#include "../game/card_data.h"
extern u8 data_02095dec[];

int func_02027258(int cardId, int bit) {
    return data_02095dec[Card_GetIndex(cardId)] & ((1u << bit) << 4);
}
