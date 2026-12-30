#include "../game/ov020_shared.h"

extern int func_ov020_0223d7c8(void);

int func_ov020_0223cf90(void) {
    if (data_ov020_0227d460.unk12_1) {
        return 1;
    }
    return func_ov020_0223d7c8();
}
