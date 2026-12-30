#include "../game/ov020_battle.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_RequestDamageStep(int value);

int Ov020_ResolveRedirectAttackToFittingTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (gOv020_Duel.flags & 1) {
            return 0;
        }
        if (!((gOv020_Duel.flags >> 1) & 1)) {
            return 0;
        }
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int target = Ov020_GetTargetSlot(effect, 0);
            int player = target & 0xff;
            int slot = ((u16)target >> 8) & 0xff;

            if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
                if (Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->card.id != 0) {
                    Ov020_QueueCommand((gOv020_Battle.player ? 0x8000 : 0) | 0x18,
                            gOv020_Battle.slot, slot, player);
                    return 0x7f;
                }
            }
        }
        return 0;
    case 0x7f:
        Ov020_RequestDamageStep(1);
        return 0;
    default:
        return 0;
    }
}
