#include "../game/ov000_shared.h"

extern void func_ov000_021bfb20(int picture, int variant, int partOfDay, int effect, char *path);
extern void *func_02006c8c(const char *path, int mode);

void func_ov000_021bda68(void) {
    char path[32];

    func_ov000_021bfb20(data_ov000_02271dbc.unk14_12, data_ov000_02271dbc.unk14_20,
        data_ov000_02271dbc.unk14_25, 0, path);
    data_ov000_02271dbc.unk0 = func_02006c8c(path, 4);
}
