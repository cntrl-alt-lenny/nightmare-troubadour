#include "../game/ov020_slot_stats.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect_steps.h"

extern int Ov020_CanActivateOnOpposingAttack(Ov020Effect *effect, Ov020Effect *unusedContext);
extern void Ov020_QueueMoveSlot(u16 source, u16 destination);
extern int func_ov020_021c0048(int player, int slot, int mode);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_RequestDamageStep(int arg0);

int Ov020_ResolveMagicArmShield(Ov020Effect *effect, Ov020Effect *previous) {
    u16 owner;
    int destination;
    int target = Ov020_GetTargetSlot(effect, 0);
    int player = (u8)target;
    int slot = (u8)((u16)target >> 8);

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateOnOpposingAttack(effect, previous) == 0) {
            return 0;
        }
        if (gOv020_Duel.flags & 1) {
            return 0;
        }
        if (!((gOv020_Duel.flags >> 1) & 1)) {
            return 0;
        }
        if (Ov020_IsTargetStillThere(effect, 0, 0) == 0) {
            return 0;
        }
        if (Ov020_EffectStillFitsSlot(effect, player, slot) == 0) {
            return 0;
        }
        owner = effect->player;
        destination = (u16)((u8)owner | ((u8)Ov020_FindFreeMonsterZone(owner) << 8));
        Ov020_QueueAddSlotEffect(player, slot, effect->id, 1, owner);
        Ov020_QueueMoveSlot(target, destination);
        if (func_ov020_021c0048(gOv020_Battle.player, gOv020_Battle.slot, 0) == 0) {
            return 0;
        }
        Ov020_QueueCommand((1 - effect->player ? 0x8000 : 0) | 0x18, gOv020_Battle.slot,
                (u8)((u16)destination >> 8), effect->player);
        return 0x7f;
    case 0x7f:
        Ov020_RequestDamageStep(1);
        return 0;
    }
    return 0;
}
