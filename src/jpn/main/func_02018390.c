#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_02019880(void);
extern int func_02018ad8(void);
extern int func_02012dec(void);


int func_02018390(void) {
    UnkStruct_02060f9c *entry;

    func_02019880();
    entry = &data_02060270[func_02018ad8()];
    return entry->unk40[func_02012dec()];
}
