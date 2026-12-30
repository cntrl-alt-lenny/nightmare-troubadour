#include "../game/ov016_shared.h"

typedef unsigned char u8;

int func_ov016_0227530c(void) {
    Ov016Record *record = &data_ov016_02277d70[data_ov016_0227dec0.unk898];

    if (data_ov016_0227dec0.unk890_24 == 0) {
        return record->unk20[0];
    }
    return record->unk20[data_ov016_0227dec0.unk890_0];
}
