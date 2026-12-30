#include "../game/main_shared.h"

extern Main_02019a88 *func_020198c8(void);
void func_02018e1c(int id, int amount) {
    Main_02019a88 *system = func_020198c8();
    UnkStruct_0206130c *info = &data_02060620[id - 1];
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
