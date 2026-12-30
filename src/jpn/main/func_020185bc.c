#include "../game/main_shared.h"

extern Main_02019a88 *func_02019880(void);
extern int func_02018cc0(int index, int value);


int func_020185bc(int index) {
    UnkStruct_0206130c *entry;

    func_02019880();
    entry = &data_020605e0[index - 1];
    return func_02018cc0(index, entry->unk16);
}
