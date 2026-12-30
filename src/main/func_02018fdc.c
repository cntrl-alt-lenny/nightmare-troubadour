#include "game/main_shared.h"

extern Main_02019a88 *func_02019a88(void);
void func_02018fdc(int id, int amount) {
    Main_02019a88 *system = func_02019a88();
    UnkStruct_0206130c *info = &data_0206130c[id - 1];
    MainEntry *entry = &system->entries[id - 1];
    int value = entry->unkc + amount;

    if (value < 0) {
        entry->unkc = 0;
        return;
    }
    entry->unkc = value;
    if (entry->unkc > info->unka) {
        entry->unkc = info->unka;
    }
}
