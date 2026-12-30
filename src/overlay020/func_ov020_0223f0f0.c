#include "game/ov020_shared.h"

extern int func_ov020_0223f928(void);

int func_ov020_0223f0f0(void) {
    if (data_ov020_0227f840.unk12_1) {
        return 1;
    }
    return func_ov020_0223f928();
}
