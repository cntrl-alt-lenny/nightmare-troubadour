#include "../game/card_data.h"

char *func_02026ba0(int id) {
    return gCardData->unk24 + gCardData->unk20[id * 2];
}
