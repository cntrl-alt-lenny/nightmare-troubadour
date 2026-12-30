#include "game/main_shared.h"

extern Main_02019a88 *func_02019a88(void);
extern int func_02018ec8(int index, int value);


int func_0201874c(int index) {
    UnkStruct_0206130c *entry;

    func_02019a88();
    entry = &data_0206130c[index - 1];
    return func_02018ec8(index, entry->unk18);
}
