#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_02018c04(int id, int *x, int *y) {
    Main_02019a88 *system = func_020198c8();
    MainEntry *entry;

    if (id == 0) {
        *x = system->unk49c;
        *y = system->unk4a0;
        return;
    }
    entry = &system->entries[id - 1];
    *x = entry->unk4;
    *y = entry->unk8;
}
