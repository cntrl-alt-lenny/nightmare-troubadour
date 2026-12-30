#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_020198c8(void);
extern int func_02018b20(void);
extern int func_02012e34(void);


int func_020183d8(void) {
    UnkStruct_02060f9c *entry;

    func_020198c8();
    entry = &data_020602b0[func_02018b20()];
    return entry->unk40[func_02012e34()];
}
