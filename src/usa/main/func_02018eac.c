#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
void func_02018eac(int id, int value) {
    MainEntry *entry = &func_020198c8()->entries[id - 1];

    entry->unk10_0 = value;
}
