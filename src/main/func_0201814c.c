#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern unsigned int func_02018b28(int index);

void func_0201814c(void) {
    Main_02019a88 *work = func_02019a88();
    int value = func_02018b28(0);
    UnkStruct_02018270 list[16];
    int count = 0;
    int i;

    func_02018270(value, 1, list, &count);
    for (i = 0; i < 40; i++) {
        work->entries[i].unk0_0 = 0;
    }
    for (i = 0; i < count; i++) {
        work->entries[list[i].unk0 - 1].unk0_0 = value;
    }
}
