#include "../game/ov022_shared.h"

extern char data_02095ce9[];
extern char *func_02012a64(int index);

char *func_ov022_0227bb2c(int row) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;

    if (row == 0) {
        return data_02095ce9;
    }
    if (row == 1) {
        return GameText_Get(0x65);
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].name;
    }
    if (row - scene->unk204 < scene->unk1108) {
        return func_02012a64(scene->unk110c[row - scene->unk204]);
    }
    return 0;
}
