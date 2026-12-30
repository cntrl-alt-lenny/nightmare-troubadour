#include "game/main_shared.h"
#include "game/ov022_shared.h"

extern Ov022_02267e44 data_ov022_02267e44;
extern int func_02012118(Main_02094d80 *deck);
extern void *func_02012c3c(int index);
extern int func_02012b20(Main_02094d80 *deck, void *id);

int func_ov022_02264a38(int row) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    Main_02094d80 deck;

    if (row < 2) {
        return 100;
    }
    row -= 2;
    if (row < scene->unk204) {
        return func_02012118(&scene->unk208[row].unk18);
    }
    if (row - scene->unk204 < scene->unk1108) {
        func_02012b20(&deck, func_02012c3c(scene->unk110c[row - scene->unk204]));
        return func_02012118(&deck);
    }
    return 100;
}
