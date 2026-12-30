#include "../game/ov022_shared.h"

int func_ov022_02279868(int row) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;

    if (row == 0) {
        return 0;
    }
    if (row == 1) {
        return 4;
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].deck.sideCount != 0 ? 2 : 1;
    }
    if (row - scene->unk204 < scene->unk1108) {
        return 3;
    }
    return 4;
}
