#include "game/ov000_object.h"
#include "game/ov000_shared.h"
#include "game/ov011_shared.h"

void func_ov011_022680e4(u32 value) {
    int i;

    for (i = 0; i < sizeof(data_ov011_0227cf08) / sizeof(data_ov011_0227cf08[0]); i++) {
        func_ov000_021bb6b4(&data_ov011_0227cf08[i].unk0, value);
        func_ov000_021bb6b4(&data_ov011_0227cf08[i].unkdc, value);
    }
}
