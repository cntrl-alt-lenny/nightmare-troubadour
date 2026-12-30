#include "game/ov020_turn_view.h"

extern void Ov020_ShowPrompt(int player, int text);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_ConfirmSurrender(void) {
    switch (data_ov020_0228204c.actionState) {
    case 0:
        if (data_ov020_0228204c.turnCount + 1 < 10) {
            Ov020_ShowPrompt(data_ov020_0228204c.selectionPlayer, 0x52);
            data_ov020_0228204c.selectionDone = 0;
            return;
        }
        Ov020_AskYesNo(6);
        data_ov020_0228204c.actionState++;
        return;
    case 1:
        if (data_ov020_0228204c.dialogResult != 0) {
            Ov020_QueueCommand((data_ov020_0228204c.selectedPlayer != 0 ? 0x8000 : 0) | 0x22, 1, 0, 0);
        }
        data_ov020_0228204c.selectionDone = 0;
        return;
    }
}
