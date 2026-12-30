#include "../game/ov020_prompt.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_ConfirmSurrender(void) {
    switch (data_ov020_0227f9cc.actionState) {
    case 0:
        if (data_ov020_0227f9cc.turnCount + 1 < 10) {
            Ov020_ShowPrompt(data_ov020_0227f9cc.selectionPlayer, 0x52);
            data_ov020_0227f9cc.selectionDone = 0;
            return;
        }
        Ov020_AskYesNo(6);
        data_ov020_0227f9cc.actionState++;
        return;
    case 1:
        if (data_ov020_0227f9cc.dialogResult != 0) {
            Ov020_QueueCommand((data_ov020_0227f9cc.selectedPlayer != 0 ? 0x8000 : 0) | 0x22, 1, 0, 0);
        }
        data_ov020_0227f9cc.selectionDone = 0;
        return;
    }
}
