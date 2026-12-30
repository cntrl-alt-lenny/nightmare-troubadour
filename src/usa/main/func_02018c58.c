#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_02018c58(int id, int x, int y) {
    Main_02019a88 *system = func_020198c8();
    MainEntry *entry = &system->entries[id - 1];

    if (id == 0) {
        system->unk49c = x;
        system->unk4a0 = y;
    } else {
        entry->unk4 = x;
        entry->unk8 = y;
    }
}
