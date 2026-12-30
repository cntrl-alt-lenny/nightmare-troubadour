#include "game/main_shared.h"

extern Main_02019a88 *func_02019a88(void);
extern int func_02019048(int id);
extern void func_02018fdc(int a, int b);


void func_02018780(int index) {
    UnkStruct_0206130c *entry;
    int value;

    func_02019a88();
    value = func_02019048(index);
    entry = &data_0206130c[index - 1];
    func_02018fdc(index, entry->unke + value);
}
