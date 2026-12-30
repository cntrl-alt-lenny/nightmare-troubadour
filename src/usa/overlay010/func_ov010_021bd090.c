#include "../game/ov003_shared.h"

extern int func_ov003_021b5a50(Ov003_021bb224 *self, int arg1);

int func_ov010_021bd090(void *arg0, int arg1) {
    func_ov003_021b5a50(&data_ov003_021b9184, -1);
    func_ov003_021b59dc(&data_ov003_021b9184, arg1);
    return 1;
}
