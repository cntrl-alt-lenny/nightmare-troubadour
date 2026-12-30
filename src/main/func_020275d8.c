#include "game/card_data.h"

extern u8 data_020976ac[];

int func_020275d8(int id) {
    return (u8)(data_020976ac[Card_GetIndex(id)] & 0xf);
}
