#include "../game/main_shared.h"
typedef struct Main_02019a88 Main_02019a88;

extern Main_02019a88 *func_020198c8(void);
extern int func_02018b20(void);
extern int func_02012e34(void);


int func_02018408(int kind) {
    UnkStruct_02060f9c *entry;
    int index;
    u8 *values;

    func_020198c8();
    entry = &data_020602b0[func_02018b20()];
    index = func_02012e34();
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
