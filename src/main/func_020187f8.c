#include "game/main_shared.h"
extern Main_02019a88 *func_02019a88(void);
extern unsigned int func_02018abc(int index);
extern int func_02018ae8(void);
extern unsigned int func_02018b18(void);
extern void func_02018fdc(int id, int amount);
extern void func_02018f88(int id, int value);

void func_020187f8(int id) {
    Main_02019a88 *work = func_02019a88();
    UnkStruct_0206130c *info = &data_0206130c[id - 1];
    MainEntry *entry = &work->entries[id - 1];
    int bonus = 0;

    switch (func_02018abc(id)) {
    case 0:
        bonus = 50;
        break;
    case 1:
        bonus = 25;
        break;
    }
    func_02018fdc(id, info->unkC + bonus + func_02018ae8() + func_02018b18());
    func_02018f88(id, 0);
    work->unk47c_4 = id;
    entry->unk10_1++;
}
