#include "../game/main_shared.h"

extern Main_02019a88 *func_020198c8(void);
extern int func_02018e88(int id);
extern void func_02018e1c(int a, int b);


void func_020185c0(int index) {
    UnkStruct_0206130c *entry;
    int value;

    func_020198c8();
    value = func_02018e88(index);
    entry = &data_02060620[index - 1];
    func_02018e1c(index, entry->unke + value);
}
