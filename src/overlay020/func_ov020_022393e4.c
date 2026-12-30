#include "game/ov020_request_values.h"
#include "game/ov020_turn_view.h"

extern unsigned int Ov020_Random(unsigned int upperBound);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);
extern int Ov020_AskYesNo(int text);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int func_ov020_022393e4(void) {
    int player = data_ov020_0228204c.requestPlayer;
    int slotOrId = data_ov020_02282a4c.requestValues[0];

    switch (data_ov020_0228204c.requestState) {
    case 0:
        data_ov020_02282a4c.replyValues[0] = Ov020_Random(6) + 1;
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x5b, slotOrId, data_ov020_02282a4c.replyValues[0], 0);
        data_ov020_0228204c.requestState++;
        return 0;
    case 1:
        if (Ov020_SlotHasEffectKind(player, 11, 0x16a5, 1) != 0 &&
                Ov020_SlotHasEffectKind(player, 11, 0x16a5, 2) == 0) {
            Ov020_AskYesNo(0x120);
            data_ov020_0228204c.requestState++;
            return 0;
        }
        return 1;
    case 2:
        if (data_ov020_0228204c.dialogResult == 0) {
            return 1;
        }
        Ov020_QueueShowCardEffect(player, 0x16a5);
        Ov020_QueueAddPlayerEffect(player, 0x16a5, 2, 0);
        data_ov020_0228204c.requestState = 0;
        return 0;
    }
    return 0;
}
