#include "../game/ov020_slot_stats.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern int func_ov020_021e5804(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021d5418(Ov020Effect *effect, int player, int slot, int toPlayer, int toSlot);
extern void Ov020_QueueLinkSlots(int player, u16 source, u16 target, int kind);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_0223efb8(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_AddToDuelRecord(int id, int amount);

int func_ov020_02211f88(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
            return 0;
        }
        if (effect->slot <= 4) {
            if (Ov020_IsTargetStillThere(effect, 0, 0)) {
                int target = Ov020_GetTargetSlot(effect, 0);
                int player = (u8)target;
                int slot = (u8)((u16)target >> 8);

                gOv020_Chain.resolveValue = Ov020_FindFreeSpellZone(effect->player);
                if (func_ov020_021e5804(effect, player, slot) == 1 &&
                        gOv020_Chain.resolveValue >= 0) {
                    func_ov020_021d5418(effect, effect->player, effect->slot, effect->player,
                            gOv020_Chain.resolveValue);
                    Ov020_QueueLinkSlots(effect->player,
                            (u16)((u8)effect->player | ((u8)gOv020_Chain.resolveValue << 8)),
                            (u16)((u8)player | ((u8)slot << 8)), 0xb);
                    return 0x7f;
                }
            }
        } else {
            gOv020_Chain.resolveValue = Ov020_FindFreeMonsterZone(effect->player);
            if (gOv020_Chain.resolveValue >= 0 && Ov020_CanSpecialSummon(effect->player)) {
                func_ov020_0223efb8(effect->player,
                        &Ov020_GetSlot(effect->player, effect->slot)->card, 1, 0, 0);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov020_QueueAddSlotEffect(effect->player, gOv020_Chain.resolveValue, 0xfb6, 2, 0);
        if (effect->player == gOv020_DuelInfo.localPlayer) {
            Ov020_AddToDuelRecord(0x15, 1);
        }
        return 0;
    }
    return 0;
}
