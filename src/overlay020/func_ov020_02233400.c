#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov020_022336c0(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_ShowPrompt(int player, int text);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void func_ov020_0222c5d8(int kind);
extern int func_ov020_021dc4f0(int player, int count, int reason);
extern void func_ov020_02220e5c(int event, u32 details);

int func_ov020_02233400(void) {
    int blocked;
    int player = data_ov020_0228204c.turnPlayer;
    int skipTurn = (Ov020_GetSlot(player, 0xb)->flags >> 23) & 1;

    if ((Ov020_GetSlot(player, 0xb)->flags & 1) || skipTurn) {
        blocked = 1;
    } else {
        blocked = 0;
    }
    switch (data_ov020_0228204c.stepState) {
    case 0:
        blocked |= Ov020_SlotHasEffect(player, 0xb, 0x14ff);
        if (blocked | Ov020_SlotHasEffect(player, 0xb, 0x1548)) {
            if (gOv020_PlayerTypes[player] == 1 && func_ov020_022336c0(player)) {
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x22), 0, 0, 0);
            } else if (skipTurn) {
                Ov020_ShowPrompt(player, 0x132);
            } else {
                Ov020_ShowPrompt(player, 0x133);
            }
            Ov020_QueueSetPlayerFlag(player, 0, 0);
            return 1;
        }
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0xb), 0, 0, 0);
        Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x27), 0xd, 0, 0);
        data_ov020_0228204c.stepState++;
        return 0;
    case 1:
        data_ov020_0228204c.stepState++;
        return 0;
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            data_ov020_0228204c.stepState += 2;
        } else {
            func_ov020_0222c5d8(1);
            data_ov020_0228204c.stepState++;
        }
        return 0;
    case 3:
        if (data_ov020_0228204c.selectionDone) {
            if (data_ov020_0228204c.selectedAction == 0xc) {
                data_ov020_0228204c.stepState++;
                return 0;
            }
            data_ov020_0228204c.actionRunning = 1;
            data_ov020_0228204c.stepState--;
            return 0;
        }
        data_ov020_0228204c.stepState--;
        return 0;
    case 4:
        func_ov020_021dc4f0(player, 1, 0);
        data_ov020_0228204c.stepState++;
        return 0;
    case 5:
        func_ov020_02220e5c(1, 0);
        data_ov020_0228204c.stepState++;
        return 0;
    }
    return 1;
}
