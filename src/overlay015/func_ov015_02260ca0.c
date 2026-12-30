#include "game/ov000_shared.h"

/* Each four-byte entry starts with an ID. The shared Ov015Entry starts with a draw callback. */
typedef struct {
    u8 unk0;
    u8 pad1[3];
} Ov015Entry;

extern Ov015Entry data_ov015_022697b4[][2];

extern Ov000Unk *data_ov015_0226b018[4];

Ov000Unk *func_ov015_02260ca0(int index) {
    return data_ov015_0226b018[data_ov015_022697b4[data_ov015_0226b4a8.unk494_0][index].unk0];
}
