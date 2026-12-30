#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
int func_020187fc(int id, int result) {
    MainEntry *entry = &func_02019880()->entries[id - 1];

    return entry->unk14[result];
}
