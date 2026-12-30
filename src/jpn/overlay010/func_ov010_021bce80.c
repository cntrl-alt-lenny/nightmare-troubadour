#include "../game/ov003_shared.h"

extern int func_ov003_021b58dc(Ov003_021bb224 *self, int arg1);

int func_ov010_021bce80(void *arg0, int arg1) {
    func_ov003_021b58dc(&data_ov003_021b8fa4, -1);
    func_ov003_021b5868(&data_ov003_021b8fa4, arg1);
    return 1;
}
