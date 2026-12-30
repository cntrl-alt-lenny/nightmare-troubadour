#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
unsigned int func_02018b28(int index) {
    Main_02019a88 *work = func_02019a88();
    MainEntry *entry = &work->entries[index - 1];

    if (index != 0) {
        return entry->unk0_0;
    } else {
        return work->unk47c_0;
    }
}
