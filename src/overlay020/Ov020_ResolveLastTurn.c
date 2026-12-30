#include "game/ov020_chain.h"
#include "game/ov020_slot_effects.h"
#include "game/ov020_prompt.h"
#include "game/ov020_duel.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern void func_ov020_0224e1c8(int player, int id, Ov020SlotTest test);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern u32 Ov020_SendSlotsToGrave(Ov020Effect *effect, u32 mask);
extern void func_ov020_021d4d9c(int player, void *card, int a);

int Ov020_ResolveLastTurn(Ov020Effect *effect) {
    if (effect->category == 0) {
        switch (gOv020_Chain.resolveResult) {
        case 0x80:
            if (gOv020_Duel.flags & 1) {
                return 0;
            }
            gOv020_Chain.targetIndex = 0x10;
            if (Ov020_CountFittingSlots(effect) != 0) {
                if (gOv020_PlayerTypes[effect->player] == 1) {
                    func_ov020_0224e1c8(effect->player, effect->id, Ov020_EffectStillFitsSlot);
                } else {
                    Ov020_ShowPrompt(effect->player, 0x7c);
                    func_ov020_0222c53c(Ov020_EffectStillFitsSlot);
                }
                return 0x7f;
            }
            return 0x7d;
        case 0x7f:
            if (Ov020_IsTargetPicked() == 0) {
                return 0x80;
            }
            gOv020_Chain.targetIndex = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
            return 0x7e;
        case 0x7e:
            if (gOv020_Chain.targetIndex <= 4) {
                Ov020_QueueAddSlotEffect(effect->player, gOv020_Chain.targetIndex, effect->id, 1, 0);
            }
            return 0x7d;
        case 0x7d: {
            u32 mask = -1;
            if (gOv020_Chain.targetIndex != 0x10) {
                mask &= ~(1 << (gOv020_Chain.targetIndex + (effect->player << 4)));
            }
            Ov020_SendSlotsToGrave(effect, mask);
            return 0x7c;
        }
        case 0x7c: {
            int i;
            for (i = 0; i < 2; i++) {
                int side = data_ov020_0228204c.turnPlayer ^ i;
                Ov020Player *row = &gOv020_Duel.players[side & 1];
                if (row->handCount != 0) {
                    func_ov020_021d4d9c(side, row->hand, 0);
                    return 0x7c;
                }
            }
            return 0x7b;
        }
        case 0x7b:
            Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 1, 0);
            return 0;
        }
    }
    return 0;
}
