#include "../game/ov020_slot_effects.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_turn_view.h"

extern unsigned int Ov020_Random(unsigned int upperBound);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021c23c8(int player, int cardId);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int Ov020_GetDuelRecord(int id);
extern void Ov020_UpdateDuelRecordMax(int id, int value);
extern void Ov020_SetDuelRecord(int id, int value);

int func_ov020_02237174(void) {
    int packed = data_ov020_022803cc.requestValues[1];
    int player = data_ov020_0227f9cc.requestPlayer;
    int count = packed & 0xff;
    int prediction = (packed >> 8) & 0xff;
    int slot = data_ov020_022803cc.requestValues[0];
    int i;

    switch (data_ov020_0227f9cc.requestState) {
    case 0:
        data_ov020_022803cc.replyValues[0] = 0;
        data_ov020_022803cc.replyValues[1] = 0;
        for (i = 0; i < count; i++) {
            int toss = Ov020_Random(2);
            data_ov020_022803cc.replyValues[0] = toss + (data_ov020_022803cc.replyValues[0] << 1);
            data_ov020_022803cc.replyValues[1] += toss == prediction ? 1 : 0;
        }
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x5a, slot, (u8)count | ((u8)prediction << 8),
                           data_ov020_022803cc.replyValues[0]);
        data_ov020_0227f9cc.requestState++;
        return 0;
    case 1:
        if (func_ov020_021c23c8(player, 0x150f) != 0 && Ov020_SlotHasEffect(player, 0xb, 0x150f) == 0) {
            if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0227f9cc.dialogResult = data_ov020_022803cc.replyValues[1] <= count / 2 ? 1 : 0;
            } else {
                Ov020_AskYesNo(0x11f);
            }
            data_ov020_0227f9cc.requestState++;
            return 0;
        }
        break;
    case 2:
        if (data_ov020_0227f9cc.dialogResult != 0) {
            Ov020_QueueShowActiveCardEffects(player, 0x150f);
            Ov020_QueueAddPlayerEffect(player, 0x150f, 1, 0);
            data_ov020_0227f9cc.requestState = 0;
            return 0;
        }
        break;
    }
    if (player == gOv020_DuelInfo.localPlayer) {
        if (data_ov020_022803cc.replyValues[1] > count / 2) {
            Ov020_AddToDuelRecord(0x16, 1);
            Ov020_UpdateDuelRecordMax(0x17, Ov020_GetDuelRecord(0x16));
        } else {
            Ov020_SetDuelRecord(0x16, 0);
        }
    }
    return 1;
}
