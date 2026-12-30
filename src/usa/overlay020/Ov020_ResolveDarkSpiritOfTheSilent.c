#include "../game/ov020_battle.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueSetDuelFlag(int a, int b);
extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
extern void Ov020_RequestDamageStep(int a);

int Ov020_ResolveDarkSpiritOfTheSilent(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (effect->effectNegated) return 0;
        if (gOv020_Duel.flags & 1) return 0;
        if (!((gOv020_Duel.flags >> 1) & 1)) return 0;
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            int target = Ov020_GetTargetSlot(effect, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);
            if (Ov020_GetSlot(player, slot)->faceUp) {
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x1a), (u16)slot, 1, 0);
                Ov020_QueueSetDuelFlag(1, 0);
            }
        }
        if (Ov020_IsTargetStillThere(effect, 1, 0)) {
            int target = Ov020_GetTargetSlot(effect, 1);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);
            if (Ov020_GetSlot(player, slot)->faceUp) {
                if (Ov020_GetSlot(player, slot)->battlePosition) {
                    Ov020_TryChangePosition(effect, player, slot, 0, 0);
                }
                if ((u32)gOv020_Battle.otherSlot >= 5) {
                    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x19), (u16)slot, 1, 0);
                } else {
                    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x18), (u16)slot,
                            (u16)gOv020_Battle.otherSlot, (u16)gOv020_Battle.other);
                }
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov020_RequestDamageStep(0);
        return 0;
    default:
        return 0;
    }
}
