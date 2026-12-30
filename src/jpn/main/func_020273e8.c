#include "../game/card_data.h"

extern u8 data_02095d8c[];

int func_020273e8(int id) {
    return (u8)(data_02095d8c[Card_GetIndex(id)] & 0xf);
}
