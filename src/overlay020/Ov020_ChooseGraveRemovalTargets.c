#include "game/ov020_chain_state.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

typedef int (*Ov020SlotTest)(Ov020Effect *effect, int player, int slot);

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_021c9d34(int player);
extern int Ov020_CountMonsters(int player);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);
extern int Ov020_CountSlotsWhere(Ov020Effect *effect, Ov020SlotTest test);
extern void func_ov020_0222c53c(Ov020SlotTest filter);
extern int func_ov020_0221c96c(Ov020Effect *effect, int player, int slot);

int Ov020_ChooseGraveRemovalTargets(Ov020Effect *effect) {
    u32 i;
    Ov020CardWord *chosen;
    int hasEffect = Ov020_SlotHasEffect(effect->player, 11, 0x14a0);
    int limit = 0;

    switch (effect->id) {
    case 0x1515:
        limit = 1;
        break;
    case 0x12ed:
    case 0x1480:
        limit = 2;
        break;
    case 0x12f9:
        limit = 5;
        break;
    }
    switch (gOv020_Chain.choiceState) {
    case 0:
        effect->targetCount = 0;
        effect->choiceCount = effect->targetCount;
        if (func_ov020_021c9d34(effect->player) == 0) {
            return 1;
        }
        if (hasEffect) {
            if (Ov020_CountMonsters(effect->player) == 0) {
                return 1;
            }
        } else if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 1;
        }
        if (effect->id != 0x1480) {
            data_ov020_0228204c.dialogResult = 1;
        } else if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.dialogResult = hasEffect == 0;
        } else {
            Ov020_AskYesNo(0x4f);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 1;
        }
        gOv020_Chain.handlerState = 0;
        if (hasEffect) {
            Ov020_QueueShowCardEffect(effect->player, 0x14a0);
            Ov020_ShowPrompt(effect->player, 0x50);
            gOv020_Chain.choiceState = 10;
            return 0;
        }
        if (gOv020_PlayerTypes[effect->player] != 1) {
            Ov020_ShowPrompt(effect->player, 0x56);
        }
        gOv020_Chain.choiceState++;
        return 0;
    case 2:
        Ov020_OpenCardList(effect->player, (limit < 32 ? limit : 32) + 0x27, effect->id, 0);
        gOv020_Chain.choiceState++;
        return 0;
    case 3:
        for (i = 0; i < data_ov020_0228204c.dialogResult; i++) {
            chosen = Ov020_GetListCardByOrder(i + 1);
            Ov020_QueueShowTargetCopy(chosen->player, 14, chosen->player + chosen->index * 2);
            Ov020_AppendEffectChoice(effect, chosen->player + chosen->index * 2);
        }
        return 1;
    case 10:
        if (Ov020_CountSlotsWhere(effect, func_ov020_0221c96c) <= effect->choiceCount) {
            return 1;
        }
        func_ov020_0222c53c(func_ov020_0221c96c);
        gOv020_Chain.choiceState++;
        return 0;
    case 11:
        if (Ov020_IsTargetPicked()) {
            Ov020_AddTarget(effect, data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            if (++gOv020_Chain.handlerState == limit) {
                return 1;
            }
        } else if (gOv020_Chain.handlerState != 0 || effect->id == 0x1480) {
            return 1;
        }
        gOv020_Chain.choiceState--;
        return 0;
    }
    return 1;
}
