#include "../game/ov020_prompt.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_turn_view.h"

extern void func_ov020_02229bec(int player, int card);

void Ov020_ChooseAreaAction(int unused, int player, int filter) {
    switch (data_ov020_0227fc6c.actionState) {
    case 0:
        Ov020_ShowPrompt(player, 0x114);
        data_ov020_0227fc6c.actionState++;
        return;
    case 1:
        Ov020_OpenCardList(player, 6, 0xfffe, filter);
        data_ov020_0227fc6c.actionState++;
        return;
    case 2:
        func_ov020_02229bec(player, Ov020_GetChosenListCard()->id);
        data_ov020_0227fc6c.selectionDone = 0;
        return;
    }
}
