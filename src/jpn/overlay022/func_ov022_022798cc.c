#include "../game/ov022_shared.h"
#include "../game/save.h"

int func_ov022_022798cc(int row) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;

    if (row == 0) {
        return gSave.bytes[1536];
    }
    if (row == 1) {
        return gSave.language;
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].language;
    }
    return gSave.language;
}
