#include "game/ov022_shared.h"

extern Ov022_02267e44 data_ov022_02267e44;
extern char data_020975a9[];
extern char *func_02012c24(int index);

char *func_ov022_02264b94(int row) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;

    if (row == 0) {
        return data_020975a9;
    }
    if (row == 1) {
        return GameText_Get(0x65);
    }
    row -= 2;
    if (row < scene->unk204) {
        return scene->unk208[row].unk1;
    }
    if (row - scene->unk204 < scene->unk1108) {
        return func_02012c24(scene->unk110c[row - scene->unk204]);
    }
    return 0;
}
