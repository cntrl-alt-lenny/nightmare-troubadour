#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(Ov020Effect *effect, int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_StartMarkOncePerTurn(Ov020Effect *effect, Ov020Effect *previous);
extern int func_ov020_021c9d34(int player);
extern void Ov020_QueueShowCardEffect(int player, u16 cardId);
extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_CountMonsters(int player);
extern void func_ov020_0222c53c(TargetFilter filter);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern void func_ov020_021d4874(int player, Ov020CardWord *card, int opposing);
extern int Ov020_IsOwnOccupiedMonsterSlot(Ov020Effect *effect, int player, int slot);

int Ov020_StartRemoveFromFieldOrGrave(Ov020Effect *effect, Ov020Effect *previous) {
    int fromField;
    u32 i;

    fromField = Ov020_SlotHasEffect(effect->player, 0xb, 0x14a0);
    if (gOv020_Chain.startState == 0) {
        Ov020_StartMarkOncePerTurn(effect, previous);
        effect->targets[0] = 0;
        if (!func_ov020_021c9d34(effect->player)) {
            return -1;
        }
        if (!fromField) {
            if (!Ov020_CountListableCards(effect->player, effect->id, 0)) {
                return -1;
            }
        }
    }
    if (fromField) {
        switch (gOv020_Chain.startState) {
        case 0:
            Ov020_QueueShowCardEffect(effect->player, 0x14a0);
            Ov020_ShowPrompt(effect->player, 0x50);
            gOv020_Chain.startState++;
            return 0;
        case 1:
            if (!Ov020_CountMonsters(effect->player)) {
                return 1;
            }
            func_ov020_0222c53c(Ov020_IsOwnOccupiedMonsterSlot);
            gOv020_Chain.startState++;
            return 0;
        case 2:
            if (Ov020_IsTargetPicked()) {
                Ov020_RemoveSlotFromPlay(effect, data_ov020_0228204c.selectedPlayer,
                        data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex, 0);
                effect->targets[0]++;
                if (effect->targets[0] == 3) {
                    return 1;
                }
                gOv020_Chain.startState--;
            } else {
                if (effect->targets[0] != 0) {
                    return 1;
                }
            }
            return 0;
        }
    } else {
        switch (gOv020_Chain.startState) {
        case 0:
            Ov020_ShowPrompt(effect->player, 0x56);
            gOv020_Chain.startState++;
            return 0;
        case 1:
            Ov020_OpenCardList(effect->player, 0x2a, effect->id, 0);
            gOv020_Chain.startState++;
            return 0;
        case 2:
            for (i = 0; i < data_ov020_0228204c.dialogResult; i++) {
                func_ov020_021d4874(effect->player, Ov020_GetListCardByOrder(i + 1), 0);
            }
            effect->targets[0] = data_ov020_0228204c.dialogResult;
            gOv020_Chain.startState++;
            return 0;
        }
    }
    return 1;
}
