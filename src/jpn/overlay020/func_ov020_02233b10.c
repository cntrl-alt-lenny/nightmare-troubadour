#include "../game/ov020_prompt.h"
#include "../game/ov020_player.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_02252fa4(void);
extern void func_ov020_0222a1f0(int kind);
extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_02230db8(int player);
extern int Ov020_AskForPhase(int phases);
extern void func_ov020_0221ea74(int event, u32 details);
extern int Ov020_RunBattleStep(int player);

int func_ov020_02233b10(void) {
    int player = data_ov020_0227f9cc.turnPlayer;
    int skipBoth = (Ov020_GetSlot(player, 0xb)->flags >> 23) & 1;
    int skipFirst = Ov020_SlotHasEffect(player, 0xb, 0x13b1);

    switch (data_ov020_0227f9cc.stepState) {
    case 0:
        if (skipBoth != 0) {
            return 1;
        }
        if (skipFirst != 0) {
            data_ov020_0227f9cc.stepState = 10;
            return 0;
        }
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0xd, 0, 0, 0);
        data_ov020_0227f9cc.selectionDone = 0;
        data_ov020_0227f9cc.stepState++;
        return 0;
    case 1:
        if (data_ov020_0227f9cc.puzzle != 0) {
            Ov020_ShowPrompt(player, 5);
        }
        data_ov020_0227f9cc.stepState++;
        /* fall through */
    case 2:
        if (gOv020_PlayerTypes[player] == 1) {
            return func_ov020_02252fa4();
        }
        func_ov020_0222a1f0(2);
        data_ov020_0227f9cc.stepState++;
        return 0;
    case 3:
        if (data_ov020_0227f9cc.selectionDone != 0) {
            data_ov020_0227f9cc.actionRunning = 1;
            data_ov020_0227f9cc.stepState--;
            return 0;
        }
        switch (data_ov020_0227f9cc.selectedAction - 0xd) {
        case 3:
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0227f9cc.unk9f4 = 0;
                data_ov020_0227f9cc.battleStep = 0;
                data_ov020_0227f9cc.stepState = 0x15;
                return 0;
            }
            break;
        case 5:
            if (func_ov020_02230db8(player) != 0) {
                return 1;
            }
            break;
        }
        {
            int endMask = func_ov020_02230db8(player) != 0 ? 0x20 : 0;
            int phaseMask = Ov020_CanStillEnterBattlePhase(player) != 0 ? 8 : 0;

            phaseMask |= 1 << data_ov020_0227f9cc.phase;
            phaseMask |= endMask;
            Ov020_AskForPhase(phaseMask);
        }
        data_ov020_0227f9cc.stepState = 0x14;
        return 0;
    case 10:
        if (gOv020_PlayerTypes[player] == 1) {
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0227f9cc.dialogResult = 3;
                data_ov020_0227d1d8.step = 4;
            } else {
                data_ov020_0227f9cc.dialogResult = 5;
            }
            data_ov020_0227f9cc.stepState = 0x14;
        } else {
            Ov020_ShowPrompt(player, 0x135);
            data_ov020_0227f9cc.stepState++;
        }
        return 0;
    case 11:
        {
            int endMask = func_ov020_02230db8(player) != 0 ? 0x20 : 0;
            int phaseMask = Ov020_CanStillEnterBattlePhase(player) != 0 ? 8 : 0;

            phaseMask |= endMask;
            Ov020_AskForPhase(phaseMask);
        }
        data_ov020_0227f9cc.stepState = 0x14;
        return 0;
    case 20:
        switch (data_ov020_0227f9cc.dialogResult) {
        case 3:
            if (Ov020_CanStillEnterBattlePhase(player) != 0) {
                data_ov020_0227f9cc.unk9f4 = 0;
                data_ov020_0227f9cc.battleStep = 0;
                data_ov020_0227f9cc.stepState++;
                return 0;
            }
            break;
        case 5:
            data_ov020_0227f9cc.stepState = 30;
            return 0;
        }
        data_ov020_0227f9cc.stepState = 2;
        return 0;
    case 21:
        func_ov020_0221ea74(3, 0);
        data_ov020_0227f9cc.stepState++;
        return 0;
    case 22:
        if (Ov020_RunBattleStep(player) != 0) {
            if (data_ov020_0227f9cc.unk9f4 != 0) {
                return 1;
            }
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0xf, 0, 0, 0);
            data_ov020_0227f9cc.stepState = 2;
        }
        return 0;
    case 30:
        func_ov020_0221ea74(4, 0);
        return 1;
    }
    return 0;
}
