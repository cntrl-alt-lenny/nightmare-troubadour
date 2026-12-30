#include "game/ov020_slot_stats.h"
#include "game/ov020_slot_effects.h"
#include "game/ov020_chain_state.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_player.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 targets[3];
} Ov020EffectView;

extern int func_ov020_021d74d4(Ov020EffectView *effect, int player, int slot, int otherPlayer, int kind);
extern void Ov020_QueueLinkSlots(int player, u16 source, u16 target, int kind);
extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);

int Ov020_ResolveFormationUnion(Ov020EffectView *effect) {
    int target, player, slot, otherPlayer, otherSlot;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        switch (effect->targets[2]) {
        case 1:
        case 3:
            if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) != 0 &&
                    Ov020_IsTargetStillThere((Ov020Effect *)effect, 1, 0) != 0) {
                target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
                player = (u8)target;
                slot = ((u16)target >> 8) & 0xff;
                target = Ov020_GetTargetSlot((Ov020Effect *)effect, 1);
                otherPlayer = (u8)target;
                otherSlot = ((u16)target >> 8) & 0xff;
                /* the slot test reads the option: test each target under its own */
                effect->targets[2] = 1;
                if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) == 0) {
                    return 0;
                }
                effect->targets[2] = 3;
                if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, otherPlayer, otherSlot) == 0) {
                    return 0;
                }
                gOv020_Chain.resolveValue2 = Ov020_SlotHasEffect(player, slot, 0xfb6);
                gOv020_Chain.resolveValue = Ov020_FindFreeSpellZone(effect->player);
                if (gOv020_Chain.resolveValue >= 0) {
                    func_ov020_021d74d4(effect, player, slot, player, gOv020_Chain.resolveValue);
                    Ov020_QueueLinkSlots(effect->player,
                            (u8)player | ((u8)gOv020_Chain.resolveValue << 8),
                            (u8)otherPlayer | ((u8)otherSlot << 8), 11);
                    return 0x7f;
                }
            }
            break;
        case 2:
            if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) != 0) {
                target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
                player = (u8)target;
                slot = ((u16)target >> 8) & 0xff;
                if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) != 0) {
                    gOv020_Chain.resolveValue2 = Ov020_SlotHasEffect(player, slot, 0xfb6);
                    gOv020_Chain.resolveValue = Ov020_FindFreeMonsterZone(effect->player);
                    if (gOv020_Chain.resolveValue >= 0 &&
                            Ov020_CanSpecialSummon(effect->player) != 0) {
                        func_ov020_02241118(effect->player,
                                &Ov020_GetSlot(player, slot)->card, 1, 0, 0);
                        return 0x7f;
                    }
                }
            }
            break;
        }
        return 0;
    case 0x7f:
        if (gOv020_Chain.resolveValue2 != 0) {
            Ov020_QueueAddSlotEffect(effect->player, gOv020_Chain.resolveValue, 0xfb6, 2, 0);
        }
        return 0;
    }
    return 0;
}
