#include "game/ov016_shared.h"

typedef unsigned char u8;

extern Ov016Work data_ov016_02269080;
extern Ov016Record data_ov016_02262f4c[];

int func_ov016_022604cc(void) {
    Ov016Record *record = &data_ov016_02262f4c[data_ov016_02269080.unk898];

    if (data_ov016_02269080.unk890_24 == 0) {
        return record->unk20[0];
    }
    return record->unk20[data_ov016_02269080.unk890_0];
}
