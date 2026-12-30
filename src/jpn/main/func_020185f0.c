#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern unsigned int func_020188b4(int index);
extern int func_020188e0(void);
extern unsigned int func_02018910(void);
extern void func_02018dd4(int id, int amount);
extern void func_02018d80(int id, int value);

void func_020185f0(int id) {
    Main_02019a88 *work = func_02019880();
    UnkStruct_0206130c *info = &data_020605e0[id - 1];
    MainEntry *entry = &work->entries[id - 1];
    int bonus = 0;

    switch (func_020188b4(id)) {
    case 0:
        bonus = 50;
        break;
    case 1:
        bonus = 25;
        break;
    }
    func_02018dd4(id, info->unkC + bonus + func_020188e0() + func_02018910());
    func_02018d80(id, 0);
    work->unk47c_4 = id;
    entry->unk10_1++;
}
