#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_02252204(Ov020Effect *effect) {
    int targets;

    if (func_ov020_021ca8b8(effect->player, effect->slot)->unk14 >> 20 & 1) {
        return 0;
    }
    effect->category = 1;
    targets = Ov020_CountFittingSlotsOf(effect, 1 - effect->player);
    effect->category = 3;
    return targets != 0;
}
