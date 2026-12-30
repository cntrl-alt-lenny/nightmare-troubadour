#include "game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_02232a6c(int player) {
    if (Ov020_SlotHasEffect(player, 0xb, 0x16a1) != 0) {
        Ov020_QueueRemoveSlotEffect(player, 0xb, 0x16a1, 1);
        Ov020_ShowPrompt(player, 0x136);
        data_ov020_0228204c.battleStep = 0xd;
        data_ov020_0228204c.battleStepState = 0;
        return 0;
    }
    Ov020_QueueCommand((player ? 0x8000 : 0) | 0x17, 1, 0, 0);
    Ov020_QueueCommand((player ? 0x8000 : 0) | 0xe, 0, 0, 0);
    return 1;
}
