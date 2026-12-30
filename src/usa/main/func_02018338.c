#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern unsigned int func_020188fc(int index);
extern int func_02019018(int id);
extern int func_02018d08(int index, int value);
extern void func_02018a00(int count);

void func_02018338(void) {
    Main_02019a88 *work = func_020198c8();
    int i;

    for (i = 0; i < 40; i++) {
        int id = i + 1;
        UnkStruct_0206130c *entry = &data_02060620[id - 1];

        if (func_020188fc(id) == 0 && func_02019018(id) == 0) {
            func_02018d08(id, entry->unk14);
        }
    }
    for (i = 0; i < 40; i++) {
        work->entries[i].unk10_1 = 0;
    }
    func_02018a00(1);
}
