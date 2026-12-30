#include "game/ov020_battle.h"
#include "game/ov020_player_types.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_02235e90(int player);
extern int func_ov020_02235e28(int player);
extern int func_ov020_021c2248(int player, int slot, int mode);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern int func_ov020_022331a0(int player);
extern int func_ov020_02248f9c(int player, int slot);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_0222c5d8(int kind);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_AskYesNo(int text);
extern int Ov020_AskForPhase(int phases);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int func_ov020_022325d0(int player) {
    int slot;
    int targetSlot;
    int attackerSlot;
    int other;

    gOv020_Battle.player = player;

    switch (data_ov020_0228204c.battleStepState) {
    case 0:
        gOv020_Battle.direct = 0;
        gOv020_Battle.shortRoute = 0;
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x14, 0, 0, 0);
        data_ov020_0228204c.battleStepState++;
        return 0;

    case 1:
        if (Ov020_IsLastTurnBattle() != 0) {
            attackerSlot = func_ov020_02235e90(player);
            other = 1 - player;
            targetSlot = func_ov020_02235e28(other);
            if (attackerSlot >= 0 && targetSlot >= 0 &&
                    func_ov020_021c2248(player, attackerSlot, 1) != 0 &&
                    Ov020_CanAttackMonster(player, attackerSlot, other, targetSlot, 1) != 0) {
                gOv020_Battle.slot = func_ov020_02235e90(player);
                gOv020_Battle.fieldCostHandled = 0;
                gOv020_Battle.unk0c = 0;
                return 1;
            }
            data_ov020_0228204c.battleStep = 0xc;
            data_ov020_0228204c.battleStepState = 0;
            data_ov020_0228204c.unk9f4 = 0;
            return 0;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            if (func_ov020_02248f9c(player, func_ov020_022331a0(player) == 0) != 0) {
                gOv020_Battle.slot = data_ov020_0227f858.unk48;
                gOv020_Battle.fieldCostHandled = 0;
                gOv020_Battle.unk0c = 0;
                gOv020_Battle.replay = 0;
                return 1;
            }
            data_ov020_0228204c.battleStep = 0xc;
            data_ov020_0228204c.battleStepState = 0;
            return 0;
        }
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_021c2248(player, slot, 1) != 0) {
                Ov020_StartScreenCommand(7, player, slot, 0);
                break;
            }
        }
        func_ov020_0222c5d8(3);
        data_ov020_0228204c.battleStepState++;
        return 0;

    case 2:
        if (data_ov020_0228204c.selectionDone != 0) {
            if (data_ov020_0228204c.selectedAction == 0) {
                gOv020_Battle.slot = data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex;
                gOv020_Battle.fieldCostHandled = 0;
                gOv020_Battle.unk0c = 0;
                gOv020_Battle.replay = 0;
                Ov020_StartScreenCommand(0xb, gOv020_Battle.slot, 1 - player, -1);
                return 1;
            }
            data_ov020_0228204c.actionRunning = 1;
            data_ov020_0228204c.battleStepState--;
        } else {
            if (func_ov020_022331a0(player) != 0) {
                if (Ov020_SlotHasEffect(player, 0xb, 0x11ed) != 0) {
                    Ov020_AskYesNo(0xdd);
                    data_ov020_0228204c.battleStepState++;
                    return 0;
                }
                switch (data_ov020_0228204c.selectedAction - 0xd) {
                case 4:
                    data_ov020_0228204c.battleStep = 0xc;
                    data_ov020_0228204c.battleStepState = 0;
                    data_ov020_0228204c.unk9f4 = 0;
                    return 0;
                case 5:
                    data_ov020_0228204c.battleStep = 0xc;
                    data_ov020_0228204c.battleStepState = 0;
                    data_ov020_0228204c.unk9f4 = 1;
                    return 0;
                }
            }
            data_ov020_0228204c.battleStepState++;
            data_ov020_0228204c.dialogResult = 0;
            return 0;
        }
        return 0;

    case 3:
        if (data_ov020_0228204c.dialogResult != 0) {
            data_ov020_0228204c.battleStep = 0xc;
            data_ov020_0228204c.battleStepState = 0;
            data_ov020_0228204c.unk9f4 = 0;
            return 0;
        }
        Ov020_AskForPhase(func_ov020_022331a0(player) != 0 ? 0x38 : 8);
        data_ov020_0228204c.battleStepState++;
        return 0;

    case 4:
        switch (data_ov020_0228204c.dialogResult) {
        case 4:
            data_ov020_0228204c.battleStep = 0xc;
            data_ov020_0228204c.battleStepState = 0;
            data_ov020_0228204c.unk9f4 = 0;
            Ov020_QueueRemoveSlotEffect(player, 0xb, 0x11ed, 1);
            return 0;
        case 5:
            data_ov020_0228204c.battleStep = 0xc;
            data_ov020_0228204c.battleStepState = 0;
            data_ov020_0228204c.unk9f4 = 1;
            return 0;
        default:
            data_ov020_0228204c.battleStepState = 1;
            return 0;
        }
    }
    return 0;
}
