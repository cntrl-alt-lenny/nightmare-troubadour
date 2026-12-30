#include "../game/main_shared.h"

extern Main_02019a88 *func_020198c8(void);
extern int func_02018d08(int index, int value);


int func_02018604(int index) {
    UnkStruct_0206130c *entry;

    func_020198c8();
    entry = &data_02060620[index - 1];
    return func_02018d08(index, entry->unk16);
}
