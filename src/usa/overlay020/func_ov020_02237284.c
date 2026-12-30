#include "../game/ov020_slot_effects.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern unsigned int Ov020_Random(unsigned int upperBound);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int value);

int func_ov020_02237284(void) {
    int player = data_ov020_0227fc6c.requestPlayer;
    int slotOrId = data_ov020_0228066c.requestValues[0];

    switch (data_ov020_0227fc6c.requestState) {
    case 0:
        data_ov020_0228066c.replyValues[0] = Ov020_Random(6) + 1;
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x5b, slotOrId, data_ov020_0228066c.replyValues[0], 0);
        data_ov020_0227fc6c.requestState++;
        return 0;
    case 1:
        if (Ov020_SlotHasEffectKind(player, 11, 0x16a5, 1) != 0 &&
                Ov020_SlotHasEffectKind(player, 11, 0x16a5, 2) == 0) {
            Ov020_AskYesNo(0x120);
            data_ov020_0227fc6c.requestState++;
            return 0;
        }
        return 1;
    case 2:
        if (data_ov020_0227fc6c.dialogResult == 0) {
            return 1;
        }
        Ov020_QueueShowCardEffect(player, 0x16a5);
        Ov020_QueueAddPlayerEffect(player, 0x16a5, 2, 0);
        data_ov020_0227fc6c.requestState = 0;
        return 0;
    }
    return 0;
}
