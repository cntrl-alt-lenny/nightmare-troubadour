#include "../game/card_data.h"

u16 Card_GetIndex(int id) {
    if (id < 0xfa0) {
        return 0;
    }
    return gCardData->indices[id - 0xfa0];
}
