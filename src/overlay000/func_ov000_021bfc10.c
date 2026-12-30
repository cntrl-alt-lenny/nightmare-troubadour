#include "game/ov000_shared.h"

extern void func_ov000_021c1cb0(int picture, int variant, int partOfDay, int effect, char *path);
extern void *func_02006d98(const char *path, int mode);

void func_ov000_021bfc10(void) {
    char path[32];

    func_ov000_021c1cb0(data_ov000_0225cf3c.unk14_12, data_ov000_0225cf3c.unk14_20,
        data_ov000_0225cf3c.unk14_25, 0, path);
    data_ov000_0225cf3c.unk0 = func_02006d98(path, 4);
}
