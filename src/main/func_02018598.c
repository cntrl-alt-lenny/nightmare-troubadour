#include "game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_02019a88(void);
extern int func_02018ce0(void);
extern int func_02012ff4(void);


int func_02018598(void) {
    UnkStruct_02060f9c *entry;

    func_02019a88();
    entry = &data_02060f9c[func_02018ce0()];
    return entry->unk40[func_02012ff4()];
}
