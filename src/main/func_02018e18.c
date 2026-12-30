#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
void func_02018e18(int id, int x, int y) {
    Main_02019a88 *system = func_02019a88();
    MainEntry *entry = &system->entries[id - 1];

    if (id == 0) {
        system->unk49c = x;
        system->unk4a0 = y;
    } else {
        entry->unk4 = x;
        entry->unk8 = y;
    }
}
