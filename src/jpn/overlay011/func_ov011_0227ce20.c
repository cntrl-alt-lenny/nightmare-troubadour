#include "../game/ov000_object.h"
#include "../game/ov000_shared.h"
#include "../game/ov011_shared.h"

void func_ov011_0227ce20(u32 value) {
    int i;

    for (i = 0; i < sizeof(data_ov011_02291b68) / sizeof(data_ov011_02291b68[0]); i++) {
        func_ov000_021b9508(&data_ov011_02291b68[i].unk0, value);
        func_ov000_021b9508(&data_ov011_02291b68[i].unkdc, value);
    }
}
