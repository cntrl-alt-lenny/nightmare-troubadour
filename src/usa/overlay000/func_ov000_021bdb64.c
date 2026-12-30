#include "../game/ov000_shared.h"

extern void func_ov000_021bfc1c(int picture, int variant, int partOfDay, int effect, char *path);
extern void *func_02006cbc(const char *path, int mode);

void func_ov000_021bdb64(void) {
    char path[32];

    func_ov000_021bfc1c(data_ov000_02273f9c.unk14_12, data_ov000_02273f9c.unk14_20,
        data_ov000_02273f9c.unk14_25, 0, path);
    data_ov000_02273f9c.unk0 = func_02006cbc(path, 4);
}
