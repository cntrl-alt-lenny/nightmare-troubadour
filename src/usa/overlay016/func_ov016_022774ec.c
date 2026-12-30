#include "../game/ov016_shared.h"

typedef unsigned char u8;

int func_ov016_022774ec(void) {
    Ov016Record *record = &data_ov016_02279f50[data_ov016_022800a0.unk898];

    if (data_ov016_022800a0.unk890_24 == 0) {
        return record->unk20[0];
    }
    return record->unk20[data_ov016_022800a0.unk890_0];
}
