#include "game/ov020_shared.h"

extern int func_ov020_0223f928(void);

int func_ov020_0223f530(void) {
    if (data_ov020_0227f840.phase == 0) {
        data_ov020_0227f840.phase = 30;
    }
    return func_ov020_0223f928();
}
