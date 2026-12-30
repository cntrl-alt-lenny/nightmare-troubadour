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

extern void Ov020_BeginEventGroup(void);
extern u16 func_ov020_021bc6d8(int player, int slot, int requireActive);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveCombinationAttack(Ov020EffectView *effect, Ov020EffectView *previous) {
    int target = Ov020_GetTargetSlot((Ov020Effect *)effect, 0);
    int player = (u8)target;
    int slot = ((u16)target >> 8) & 0xff;

    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, 0) == 0) {
            return 0;
        }
        effect->targets[1] = 0;
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) != 0) {
            target = func_ov020_021bc6d8(player, slot, 0);
            player = (u8)target;
            slot = ((u16)target >> 8) & 0xff;
            if (Ov020_CanActivateSpecialSummonWithFreeZone((Ov020Effect *)effect, (Ov020Effect *)previous) != 0) {
                gOv020_Chain.resolveValue2 = Ov020_SlotHasEffect(player, slot, 0xfb6);
                gOv020_Chain.resolveValue = Ov020_FindFreeMonsterZone(effect->player);
                Ov020_StartSpecialSummonAskPosition(player, &Ov020_GetSlot(player, slot)->card, 1, 0);
                return 0x7e;
            }
        }
        return 0x7d;
    case 0x7e:
        if (gOv020_Chain.resolveValue2 != 0) {
            Ov020_QueueAddSlotEffect(effect->player, gOv020_Chain.resolveValue, 0xfb6, 2, 0);
        }
        return 0x7f;
    case 0x7d:
        if (Ov020_GetSlot(player, slot)->card.id != 0) {
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x1a, slot, 0, 0);
        }
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
