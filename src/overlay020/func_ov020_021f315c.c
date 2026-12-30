#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
    int unk9B4;
    int unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021f315c(Ov020Effect *effect) {
    if (effect->player != data_ov020_0228204c.turnPlayer) {
        return 0;
    }
    if (data_ov020_0228204c.unk9B8 != 1) {
        return 0;
    }
    return func_ov020_021ca8b8(effect->player, effect->slot)->unkC != 0;
}
