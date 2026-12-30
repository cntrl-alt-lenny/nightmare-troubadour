#include "../game/ov020_chain.h"
#include "../game/ov020_card_word.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanActivateRemoveMonstersByLevel(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonstersInGrave(int player);
extern int Ov020_AiChooseOneListCard(int player, int card, int filter);
extern void func_ov020_021d27b8(int player, Ov020CardWord *card, int opposing);
extern int Ov020_CountMonsters(int player);
extern int func_ov020_021c4ba4(int player, int slot);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int Ov020_IsOwnOccupiedMonsterSlot(Ov020Effect *effect, int player, int slot);

/* targets[0] holds whether to remove monsters, targets[1] how many. */
int Ov020_StartSkullLair(Ov020Effect *effect, Ov020Effect *previous) {
    int limit, n;
    int low, high;
    int p, s, found;
    u32 id;
    int value;

    switch (gOv020_Chain.startState) {
    case 0:
        if (effect->category == 3) {
            data_ov020_0227fc6c.dialogResult = 1;
        } else if (Ov020_CanActivateRemoveMonstersByLevel(effect, previous) == 2) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                data_ov020_0227fc6c.dialogResult = 1;
            } else {
                Ov020_AskYesNo(0x10e);
            }
        } else {
            data_ov020_0227fc6c.dialogResult = 0;
        }
        gOv020_Chain.startState++;
        return 0;
    case 1:
        effect->targets[0] = data_ov020_0227fc6c.dialogResult;
        if (data_ov020_0227fc6c.dialogResult == 0) {
            return 1;
        }
        gOv020_Chain.startState++;
        return 0;
    }
    if (Ov020_SlotHasEffect(effect->player, 11, 0x14a0) == 0) {
        switch (gOv020_Chain.startState) {
        case 2:
            if (gOv020_PlayerTypes[effect->player] == 1) {
                if (Ov020_CountMonstersInGrave(effect->player) > 12) {
                    n = 12;
                } else {
                    n = Ov020_CountMonstersInGrave(effect->player);
                }
                for (limit = n; limit > 0; limit--) {
                    effect->targets[1] = limit;
                    if (Ov020_CountFittingSlotsOf(effect, 1 - effect->player) != 0) {
                        break;
                    }
                }
                if (limit == 0) {
                    for (limit = 1; limit <= n; limit++) {
                        effect->targets[1] = limit;
                        if (Ov020_CountFittingSlotsOf(effect, effect->player) != 0) {
                            break;
                        }
                    }
                }
                data_ov020_0227fc6c.dialogResult = limit;
                gOv020_Chain.startState = 5;
                gOv020_Chain.handlerState = 0;
                return 0;
            }
            Ov020_ShowPrompt(effect->player, 0xa4);
            gOv020_Chain.startState++;
            return 0;
        case 3:
            Ov020_OpenCardList(effect->player, 0x33, effect->id, 0);
            gOv020_Chain.startState++;
            return 0;
        case 4:
            effect->targets[1] = data_ov020_0227fc6c.dialogResult;
            if (Ov020_CountFittingSlots(effect) == 0) {
                gOv020_Chain.startState--;
                return 0;
            }
            gOv020_Chain.startState++;
            gOv020_Chain.handlerState = 0;
            return 0;
        case 5:
            if ((u32)gOv020_Chain.handlerState < data_ov020_0227fc6c.dialogResult) {
                if (gOv020_PlayerTypes[effect->player] == 1) {
                    Ov020_AiChooseOneListCard(effect->player, effect->id, 0);
                } else {
                    Ov020_SelectListCardByOrder(gOv020_Chain.handlerState + 1);
                }
                func_ov020_021d27b8(effect->player, (Ov020CardWord *)Ov020_GetChosenListCard(), 0);
                gOv020_Chain.handlerState++;
                return 0;
            }
            break;
        }
    } else {
        switch (gOv020_Chain.startState) {
        case 2:
            Ov020_ShowPrompt(effect->player, 0xa4);
            gOv020_Chain.startState++;
            gOv020_Chain.handlerState = 0;
            return 0;
        case 3:
            if (Ov020_CountMonsters(effect->player) == 0) {
                gOv020_Chain.startState = 5;
                return 0;
            }
            low = gOv020_Chain.handlerState;
            high = low + Ov020_CountMonsters(effect->player);
            found = 0;
            for (p = 0; p < 2; p++) {
                for (s = 0; s < 5; s++) {
                    id = Ov020_GetSlot(p, s)->card.id;
                    value = func_ov020_021c4ba4(p, s);
                    if (id != 0 && value > low && value <= high) {
                        found = 1;
                        break;
                    }
                }
            }
            if (found == 0) {
                gOv020_Chain.startState = 5;
                return 0;
            }
            func_ov020_0222a3dc(Ov020_IsOwnOccupiedMonsterSlot);
            gOv020_Chain.startState++;
            return 0;
        case 4:
            if (Ov020_IsTargetPicked() != 0) {
                Ov020_RemoveSlotFromPlay(effect, data_ov020_0227fc6c.selectedPlayer,
                        data_ov020_0227fc6c.selectedArea + data_ov020_0227fc6c.selectedIndex, 0);
                gOv020_Chain.handlerState++;
                gOv020_Chain.startState--;
            } else if (gOv020_Chain.handlerState == 0) {
                gOv020_Chain.startState = 0;
            } else {
                effect->targets[1] = gOv020_Chain.handlerState;
                if (Ov020_CountFittingSlots(effect) != 0) {
                    gOv020_Chain.startState++;
                }
            }
            return 0;
        case 5:
            effect->targets[1] = gOv020_Chain.handlerState;
            gOv020_Chain.startState++;
            return 0;
        }
    }
    return 1;
}
