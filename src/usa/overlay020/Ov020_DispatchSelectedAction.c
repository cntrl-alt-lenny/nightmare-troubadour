#include "game/ov020_areas.h"
#include "../game/ov020_selection.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_chain.h"
#include "../game/card_text.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_summon.h"

enum {
    ACTION_LIST = 1,
    ACTION_SPECIAL_SUMMON,
    ACTION_NORMAL_SUMMON = 4,
    ACTION_FLIP_SUMMON,
    ACTION_SET_MONSTER,
    ACTION_SET_BACK_ROW,
    ACTION_POSITION_8,
    ACTION_POSITION_9,
    ACTION_SURRENDER
};
extern void func_ov020_0222b55c(void *previous);
extern void Ov020_ActivateSelectedHandMonster(void *previous);

void Ov020_DispatchSelectedAction(void) {
    int action = TURN.selectedAction;

    switch (action) {
    case ACTION_POSITION_8:
    case ACTION_POSITION_9:
        Ov020_ChangeSelectedBattlePosition((u16)action);
        return;
    case ACTION_FLIP_SUMMON:
        Ov020_StartSelectedFlipSummon();
        return;
    case ACTION_SET_MONSTER:
        Ov020_StartSelectedSummon(0, 0, 1);
        return;
    case ACTION_SET_BACK_ROW:
        func_ov020_0222b314(0, 0, 0);
        return;
    case ACTION_NORMAL_SUMMON:
        Ov020_StartSelectedSummon(1, 0, 1);
        return;
    case ACTION_SPECIAL_SUMMON:
        Ov020_StartSelectedSummon(1, 1, 0);
        return;
    case ACTION_ACTIVATE: {
        int area = TURN.selectedArea;
        switch (area) {
        case HAND:
            if (Card_IsMonster(TURN.selectedId)) {
                Ov020_ActivateSelectedHandMonster(0);
                return;
            }
            func_ov020_0222b314(1, 0, 0);
            return;
        case EXTRA_DECK:
        case DECK:
        case GRAVE:
        case REMOVED:
            Ov020_ChooseAreaAction(0, TURN.selectedPlayer, area);
            return;
        default:
            func_ov020_0222b55c(0);
            return;
        }
    }
    case ACTION_SURRENDER:
        Ov020_ConfirmSurrender();
        return;
    case ACTION_LIST:
        Ov020_OpenCardList(TURN.selectedPlayer, TURN.selectedArea - HAND, -1, TURN.selectedArea);
        TURN.selectionDone = 0;
        return;
    default:
        TURN.selectionDone = 0;
        return;
    }
}
