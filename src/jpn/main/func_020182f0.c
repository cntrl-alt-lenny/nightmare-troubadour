#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern unsigned int func_020188b4(int index);
extern int func_02018fd0(int id);
extern int func_02018cc0(int index, int value);
extern void func_020189b8(int count);

void func_020182f0(void) {
    Main_02019a88 *work = func_02019880();
    int i;

    for (i = 0; i < 40; i++) {
        int id = i + 1;
        UnkStruct_0206130c *entry = &data_020605e0[id - 1];

        if (func_020188b4(id) == 0 && func_02018fd0(id) == 0) {
            func_02018cc0(id, entry->unk14);
        }
    }
    for (i = 0; i < 40; i++) {
        work->entries[i].unk10_1 = 0;
    }
    func_020189b8(1);
}
