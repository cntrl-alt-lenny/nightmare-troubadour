#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int Ov020_CanActivateStandbyTributeForTwoTargets(Ov020Effect *effect) {
    if (effect->player != data_ov020_0228204c.turnPlayer) {
        return 0;
    }
    if (data_ov020_0228204c.phase != 1) {
        return 0;
    }
    if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC == 0) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    return Ov020_CountFittingSlots(effect) >= 2 ? 2 : 0;
}
