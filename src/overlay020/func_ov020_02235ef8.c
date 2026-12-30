#include "game/ov020_player.h"
#include "game/ov020_player_types.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_ShowPrompt(int player, int text);
extern int func_ov020_022553a8(void);
extern void func_ov020_0222c5d8(int kind);
extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_022331a0(int player);
extern int Ov020_AskForPhase(int phases);
extern void func_ov020_02220e5c(int event, u32 details);
extern int Ov020_RunBattleStep(int player);

int func_ov020_02235ef8(void) {
    int player = data_ov020_0228204c.turnPlayer;
    int skipBoth = (Ov020_GetSlot(player, 0xb)->flags >> 23) & 1;
    int skipFirst = Ov020_SlotHasEffect(player, 0xb, 0x13b1);

    switch (data_ov020_0228204c.stepState) {
    case 0:
        if (skipBoth != 0) {
            return 1;
        }
        if (skipFirst != 0) {
            data_ov020_0228204c.stepState = 10;
            return 0;
        }
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0xd, 0, 0, 0);
        data_ov020_0228204c.selectionDone = 0;
        data_ov020_0228204c.stepState++;
        return 0;
    case 1:
        if (data_ov020_0228204c.puzzle != 0) {
            Ov020_ShowPrompt(player, 5);
        }
        data_ov020_0228204c.stepState++;
        /* fall through */
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            return func_ov020_022553a8();
        }
        func_ov020_0222c5d8(2);
        data_ov020_0228204c.stepState++;
        return 0;
    case 3:
        if (data_ov020_0228204c.selectionDone != 0) {
            data_ov020_0228204c.actionRunning = 1;
            data_ov020_0228204c.stepState--;
            return 0;
        }
        switch (data_ov020_0228204c.selectedAction - 0xd) {
        case 3:
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0228204c.unk9f4 = 0;
                data_ov020_0228204c.battleStep = 0;
                data_ov020_0228204c.stepState = 0x15;
                return 0;
            }
            break;
        case 5:
            if (func_ov020_022331a0(player) != 0) {
                return 1;
            }
            break;
        }
        {
            int endMask = func_ov020_022331a0(player) != 0 ? 0x20 : 0;
            int phaseMask = Ov020_CanStillEnterBattlePhase(player) != 0 ? 8 : 0;

            phaseMask |= 1 << data_ov020_0228204c.phase;
            phaseMask |= endMask;
            Ov020_AskForPhase(phaseMask);
        }
        data_ov020_0228204c.stepState = 0x14;
        return 0;
    case 10:
        if (gOv020_PlayerTypes[player] == 1) {
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0228204c.dialogResult = 3;
                data_ov020_0227f858.step = 4;
            } else {
                data_ov020_0228204c.dialogResult = 5;
            }
            data_ov020_0228204c.stepState = 0x14;
        } else {
            Ov020_ShowPrompt(player, 0x135);
            data_ov020_0228204c.stepState++;
        }
        return 0;
    case 11:
        {
            int endMask = func_ov020_022331a0(player) != 0 ? 0x20 : 0;
            int phaseMask = Ov020_CanStillEnterBattlePhase(player) != 0 ? 8 : 0;

            phaseMask |= endMask;
            Ov020_AskForPhase(phaseMask);
        }
        data_ov020_0228204c.stepState = 0x14;
        return 0;
    case 20:
        switch (data_ov020_0228204c.dialogResult) {
        case 3:
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0228204c.unk9f4 = 0;
                data_ov020_0228204c.battleStep = 0;
                data_ov020_0228204c.stepState++;
                return 0;
            }
            break;
        case 5:
            data_ov020_0228204c.stepState = 30;
            return 0;
        }
        data_ov020_0228204c.stepState = 2;
        return 0;
    case 21:
        func_ov020_02220e5c(3, 0);
        data_ov020_0228204c.stepState++;
        return 0;
    case 22:
        if (Ov020_RunBattleStep(player) != 0) {
            if (data_ov020_0228204c.unk9f4 != 0) {
                return 1;
            }
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0xf, 0, 0, 0);
            data_ov020_0228204c.stepState = 2;
        }
        return 0;
    case 30:
        func_ov020_02220e5c(4, 0);
        return 1;
    }
    return 0;
}
