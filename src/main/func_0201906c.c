#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
void func_0201906c(int id, int value) {
    MainEntry *entry = &func_02019a88()->entries[id - 1];

    entry->unk10_0 = value;
}
