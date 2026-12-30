#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern unsigned int func_020188fc(int index);
extern int func_02018928(void);
extern unsigned int func_02018958(void);
extern void func_02018e1c(int id, int amount);
extern void func_02018dc8(int id, int value);

void func_02018638(int id) {
    Main_02019a88 *work = func_020198c8();
    UnkStruct_0206130c *info = &data_02060620[id - 1];
    MainEntry *entry = &work->entries[id - 1];
    int bonus = 0;

    switch (func_020188fc(id)) {
    case 0:
        bonus = 50;
        break;
    case 1:
        bonus = 25;
        break;
    }
    func_02018e1c(id, info->unkC + bonus + func_02018928() + func_02018958());
    func_02018dc8(id, 0);
    work->unk47c_4 = id;
    entry->unk10_1++;
}
