#include "game/main_shared.h"
#include "game/ov022_shared.h"

extern Main_02096fa8 data_02096fa8;
extern Ov022_02267e44 data_ov022_02267e44;

int func_ov022_02264b38(int row) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;

    if (row == 0) {
        return data_02096fa8.unk600;
    }
    if (row == 1) {
        return data_02096fa8.language;
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].unk0;
    }
    return data_02096fa8.language;
}
