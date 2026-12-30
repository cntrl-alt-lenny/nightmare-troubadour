#include "../game/main_shared.h"
extern Main_02019a88 *func_020198c8(void);
extern int func_02018e88(int id);

int func_02018480(int id) {
    UnkStruct_0206130c *info;
    int value;
    int sum;

    func_020198c8();
    info = &data_02060620[id - 1];
    value = func_02018e88(id);
    sum = 0;
    if (id == 0 || id >= 0x29) {
        return 0;
    }
    if (value < 0) {
        value = 0;
    }
    sum += info->unk0;
    if (sum > value || sum >= info->unka) {
        return 1;
    }
    sum += info->unk2;
    if (sum > value || sum >= info->unka) {
        return 2;
    }
    sum += info->unk4;
    if (sum > value || sum >= info->unka) {
        return 3;
    }
    sum += info->unk6;
    if (sum > value || sum >= info->unka) {
        return 4;
    }
    return 5;
}
