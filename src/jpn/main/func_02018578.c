#include "../game/main_shared.h"

extern Main_02019a88 *func_02019880(void);
extern int func_02018e40(int id);
extern void func_02018dd4(int a, int b);


void func_02018578(int index) {
    UnkStruct_0206130c *entry;
    int value;

    func_02019880();
    value = func_02018e40(index);
    entry = &data_020605e0[index - 1];
    func_02018dd4(index, entry->unke + value);
}
