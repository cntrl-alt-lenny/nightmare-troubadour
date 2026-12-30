#include "../game/card_data.h"
extern u8 data_02095d8c[];

int func_02027210(int cardId, int bit) {
    return data_02095d8c[Card_GetIndex(cardId)] & ((1u << bit) << 4);
}
