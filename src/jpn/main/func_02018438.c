#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_02018e40(int id);

int func_02018438(int id) {
    UnkStruct_0206130c *info;
    int value;
    int sum;

    func_02019880();
    info = &data_020605e0[id - 1];
    value = func_02018e40(id);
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
