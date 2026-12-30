#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_02018db0(int id);
extern int func_02018ea4(int id);
extern void func_02018e64(int id, int value);
extern void func_02018dd4(int id, int amount);
extern void func_02018d80(int id, int value);

int func_02018cc0(int id, int amount) {
    UnkStruct_0206130c *info;
    int value;
    int limit;

    func_02019880();
    value = func_02018db0(id);
    info = &data_020605e0[id - 1];
    limit = info->unk12;
    if (func_02018ea4(id) != 0) {
        amount >>= 1;
    }
    if (value < limit) {
        value += amount;
        if (value < 0) {
            value = 0;
        }
        if (value >= limit) {
            func_02018dd4(id, -(value - limit + limit * 2));
            value = limit;
            if (func_02018ea4(id) != 0) {
                func_02018e64(id, 0);
            }
        }
    } else {
        func_02018dd4(id, -amount);
    }
    func_02018d80(id, value);
    return 1;
}
