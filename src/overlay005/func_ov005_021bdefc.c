#include "game/ov003_shared.h"

extern Ov003_021b8e4c data_ov003_021bb378;
extern int func_0201efbc(void *ptr);
extern int func_ov003_021b8f94(void *unused);

int func_ov005_021bdefc(void **handle) {
    if (*handle != 0) {
        func_0201efbc(*handle);
        *handle = 0;
    }
    func_ov003_021b8f94(&data_ov003_021bb378);
    return 1;
}
