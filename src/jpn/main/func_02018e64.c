#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
void func_02018e64(int id, int value) {
    MainEntry *entry = &func_02019880()->entries[id - 1];

    entry->unk10_0 = value;
}
