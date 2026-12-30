#include "../game/ov020_prompt.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_02229964(int player, int card);

void Ov020_ChooseAreaAction(int unused, int player, int filter) {
    switch (data_ov020_0227f9cc.actionState) {
    case 0:
        Ov020_ShowPrompt(player, 0x114);
        data_ov020_0227f9cc.actionState++;
        return;
    case 1:
        Ov020_OpenCardList(player, 6, 0xfffe, filter);
        data_ov020_0227f9cc.actionState++;
        return;
    case 2:
        func_ov020_02229964(player, Ov020_GetChosenListCard()->id);
        data_ov020_0227f9cc.selectionDone = 0;
        return;
    }
}
