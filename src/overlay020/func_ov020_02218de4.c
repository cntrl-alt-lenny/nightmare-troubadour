#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int func_ov020_02218ed0(int fusionId, int index);

void func_ov020_02218de4(void) {
    int i;

    for (i = 0; i < data_ov020_02280274.unk598; i++) {
        data_ov020_02280274.unk5a4[i] = func_ov020_02218ed0(data_ov020_02280274.unk594, i);
    }
}
