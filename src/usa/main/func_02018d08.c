#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int func_02018df8(int id);
extern int func_02018eec(int id);
extern void func_02018eac(int id, int value);
extern void func_02018e1c(int id, int amount);
extern void func_02018dc8(int id, int value);

int func_02018d08(int id, int amount) {
    UnkStruct_0206130c *info;
    int value;
    int limit;

    func_020198c8();
    value = func_02018df8(id);
    info = &data_02060620[id - 1];
    limit = info->unk12;
    if (func_02018eec(id) != 0) {
        amount >>= 1;
    }
    if (value < limit) {
        value += amount;
        if (value < 0) {
            value = 0;
        }
        if (value >= limit) {
            func_02018e1c(id, -(value - limit + limit * 2));
            value = limit;
            if (func_02018eec(id) != 0) {
                func_02018eac(id, 0);
            }
        }
    } else {
        func_02018e1c(id, -amount);
    }
    func_02018dc8(id, value);
    return 1;
}
