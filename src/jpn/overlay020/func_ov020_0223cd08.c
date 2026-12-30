#include "../game/ov020_shared.h"

extern int func_ov020_0223d540(void);

int func_ov020_0223cd08(void) {
    if (data_ov020_0227d1c0.unk12_1) {
        return 1;
    }
    return func_ov020_0223d540();
}
