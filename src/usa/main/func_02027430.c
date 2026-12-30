#include "../game/card_data.h"

extern u8 data_02095dec[];

int func_02027430(int id) {
    return (u8)(data_02095dec[Card_GetIndex(id)] & 0xf);
}
