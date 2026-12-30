#include "game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_02019a88(void);
extern int func_02018ce0(void);
extern int func_02012ff4(void);


int func_020185c8(int kind) {
    UnkStruct_02060f9c *entry;
    int index;
    u8 *values;

    func_02019a88();
    entry = &data_02060f9c[func_02018ce0()];
    index = func_02012ff4();
    values = 0;
    switch (kind) {
    case 1:
        values = entry->unk0;
        break;
    case 2:
        values = entry->unk10;
        break;
    case 3:
        return 8;
    }
    return values[index];
}
