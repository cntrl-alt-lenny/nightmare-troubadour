#include "game/ov020_list_actions.h"
#include "game/ov020_turn_view.h"

extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0222bd4c(int player, int card);

void Ov020_ChooseAreaAction(int unused, int player, int filter) {
    switch (data_ov020_0228204c.actionState) {
    case 0:
        Ov020_ShowPrompt(player, 0x114);
        data_ov020_0228204c.actionState++;
        return;
    case 1:
        Ov020_OpenCardList(player, 6, 0xfffe, filter);
        data_ov020_0228204c.actionState++;
        return;
    case 2:
        func_ov020_0222bd4c(player, Ov020_GetChosenListCard()->id);
        data_ov020_0228204c.selectionDone = 0;
        return;
    }
}
