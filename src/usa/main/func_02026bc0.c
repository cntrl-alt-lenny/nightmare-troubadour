#include "../game/card_data.h"

char *func_02026bc0(int index) {
    return gCardData->unk28 + gCardData->unk20[index * 2 + 1];
}
