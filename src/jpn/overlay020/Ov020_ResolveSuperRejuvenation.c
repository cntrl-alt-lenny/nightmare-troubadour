#include "../game/ov020_chain_state.h"

extern int func_ov020_021ba158(int player, int slot, int effectId, int wantedKind);
extern int Ov020_QueueEffectDraw(int player, int count);

int Ov020_ResolveSuperRejuvenation(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        gOv020_Chain.resolveValue = func_ov020_021ba158(effect->player, 11, effect->id, 2);
        return 0x7f;
    case 0x7f:
        if (gOv020_Chain.resolveValue == 0) {
            return 0;
        }
        Ov020_QueueEffectDraw(effect->player, 1);
        gOv020_Chain.resolveValue--;
        return 0x7f;
    }
    return 0;
}
