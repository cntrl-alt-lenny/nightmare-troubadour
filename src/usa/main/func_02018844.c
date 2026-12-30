#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
int func_02018844(int id, int result) {
    MainEntry *entry = &func_020198c8()->entries[id - 1];

    return entry->unk14[result];
}
