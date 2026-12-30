#include "../game/ov022_shared.h"

extern char data_02095c89[];
extern char *func_02012a1c(int index);

char *func_ov022_02279928(int row) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;

    if (row == 0) {
        return data_02095c89;
    }
    if (row == 1) {
        return GameText_Get(0x65);
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].name;
    }
    if (row - scene->unk204 < scene->unk1108) {
        return func_02012a1c(scene->unk110c[row - scene->unk204]);
    }
    return 0;
}
