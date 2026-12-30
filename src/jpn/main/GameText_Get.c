#include "../game/card_data.h"

char *GameText_Get(int id) {
    return gCardData->gameText + gCardData->gameOffsets[id];
}
