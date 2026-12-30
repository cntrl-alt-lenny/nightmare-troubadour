#include "../game/ov020_effect_steps.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_summon.h"
#include "../game/ov020_player.h"
#include "../game/ov020_chain_state.h"

extern int Ov020_CanActivateSetTwoCardsDuringEnemyBattle(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void Ov020_OpenCardList(int player, int mode, int card, int filter);
extern void func_ov020_021d38a0(int player, int slot, u16 id, int opposing);
extern int Ov020_FindFreeMonsterZone(int player);
extern void Ov020_SelectListCardByOrder(int index);
extern void Ov020_QueueWait(int threshold);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021d23b4(int player, u32 mask);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_0221ecfc(int event, u32 details);
extern void Ov020_EndEventGroup(void);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveMagicalHats(Ov020Effect *effect, Ov020Effect *context) {
    /* Only the low half is set. Reading through a union changes the event stores. */
    Ov020SummonEvent details;
    int packed, count, slot;
    int i, j, event;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 128:
        if (!Ov020_CanActivateSetTwoCardsDuringEnemyBattle(effect, context)) {
            return 0;
        }
        if (!Ov020_IsTargetStillThere(effect, 0, 0)) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) < 2) {
            Ov020_ShowPrompt(effect->player, 13);
            return 0;
        }
        effect->targets[4] = effect->packedTargets[0].copy;
        packed = Ov020_GetTargetSlot(effect, 0);
        effect->targets[0] = (u8)((u16)packed >> 8);
        return 126;
    case 126:
        Ov020_ShowPrompt(effect->player, 32);
        return 125;
    case 125:
        Ov020_OpenCardList(effect->player, 8, effect->id, 0);
        return 124;
    case 124:
        gOv020_Chain.resolveValue2 = Ov020_GetSlot(effect->player, effect->targets[0])->faceUp
                + Ov020_GetSlot(effect->player, effect->targets[0])->battlePosition * 2;
        func_ov020_021d38a0(effect->player, effect->targets[0], effect->id, 0);
        gOv020_Chain.resolveValue = 0;
        return 123;
    case 123:
        count = gOv020_Chain.resolveValue;
        if (count < 2) {
            slot = Ov020_FindFreeMonsterZone(effect->player);
            Ov020_SelectListCardByOrder(count + 1);
            Ov020_QueueWait(15);
            func_ov020_0223efb8(effect->player, Ov020_GetChosenListCard(), 0, 1, 0);
            effect->targets[count + 1] = slot;
            gOv020_Chain.resolveValue++;
            return 123;
        }
        gOv020_Chain.resolveValue = 0;
        return 122;
    case 122:
        for (i = 0; i < 3; i++) {
            Ov020_QueueAddSlotEffect(effect->player, effect->targets[i], effect->id, 1, 0);
        }
        return 121;
    case 121:
        func_ov020_021d23b4(effect->player,
                (1 << effect->targets[0]) | (1 << effect->targets[1]) | (1 << effect->targets[2]));
        return 120;
    case 120:
        Ov020_BeginEventGroup();
        for (j = 0; j < 3; j++) {
            slot = effect->targets[j];
            details.player = effect->player;
            details.slot = slot;
            details.faceUp = Ov020_GetSlot(effect->player, slot)->faceUp;
            details.position = Ov020_GetSlot(effect->player, slot)->battlePosition;
            details.copy = Ov020_GetSlot(effect->player, slot)->card.index * 2
                    + Ov020_GetSlot(effect->player, slot)->card.player;
            details.bit15 = 0;
            if (details.copy == effect->targets[4]) {
                if (gOv020_Chain.resolveValue2 != details.faceUp + (details.position << 1)) {
                    event = 0;
                    if (details.faceUp != (gOv020_Chain.resolveValue2 & 1)) {
                        if (!details.faceUp) {
                            event = 9;
                        }
                    } else {
                        event = 11;
                    }
                    if (event) {
                        func_ov020_0221ecfc((u16)event, *(u32 *)&details);
                    }
                }
            } else {
                func_ov020_0221ecfc(8, *(u32 *)&details);
            }
        }
        Ov020_EndEventGroup();
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    default:
        return 0;
    }
}
