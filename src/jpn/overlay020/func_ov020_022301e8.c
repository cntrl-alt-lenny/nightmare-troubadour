#include "../game/ov020_prompt.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_02233aa8(int player);
extern int func_ov020_02233a40(int player);
extern int func_ov020_021c0048(int player, int slot, int mode);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern int func_ov020_02230db8(int player);
extern int func_ov020_02246bb4(int player, int slot);
extern int func_ov020_02255098(int kind, int a, int b, int c);
extern void func_ov020_0222a1f0(int kind);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_AskForPhase(int phases);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int func_ov020_022301e8(int player) {
    int slot;
    int targetSlot;
    int attackerSlot;
    int other;

    gOv020_Battle.player = player;

    switch (data_ov020_0227f9cc.battleStepState) {
    case 0:
        gOv020_Battle.direct = 0;
        gOv020_Battle.shortRoute = 0;
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x14, 0, 0, 0);
        data_ov020_0227f9cc.battleStepState++;
        return 0;

    case 1:
        if (Ov020_IsLastTurnBattle() != 0) {
            attackerSlot = func_ov020_02233aa8(player);
            other = 1 - player;
            targetSlot = func_ov020_02233a40(other);
            if (attackerSlot >= 0 && targetSlot >= 0 &&
                    func_ov020_021c0048(player, attackerSlot, 1) != 0 &&
                    Ov020_CanAttackMonster(player, attackerSlot, other, targetSlot, 1) != 0) {
                gOv020_Battle.slot = func_ov020_02233aa8(player);
                gOv020_Battle.fieldCostHandled = 0;
                gOv020_Battle.unk0c = 0;
                return 1;
            }
            data_ov020_0227f9cc.battleStep = 0xc;
            data_ov020_0227f9cc.battleStepState = 0;
            data_ov020_0227f9cc.unk9f4 = 0;
            return 0;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            if (func_ov020_02246bb4(player, func_ov020_02230db8(player) == 0) != 0) {
                gOv020_Battle.slot = data_ov020_0227d1d8.unk48;
                gOv020_Battle.fieldCostHandled = 0;
                gOv020_Battle.unk0c = 0;
                gOv020_Battle.replay = 0;
                return 1;
            }
            data_ov020_0227f9cc.battleStep = 0xc;
            data_ov020_0227f9cc.battleStepState = 0;
            return 0;
        }
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_021c0048(player, slot, 1) != 0) {
                func_ov020_02255098(7, player, slot, 0);
                break;
            }
        }
        func_ov020_0222a1f0(3);
        data_ov020_0227f9cc.battleStepState++;
        return 0;

    case 2:
        if (data_ov020_0227f9cc.selectionDone != 0) {
            if (data_ov020_0227f9cc.selectedAction == 0) {
                gOv020_Battle.slot = data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex;
                gOv020_Battle.fieldCostHandled = 0;
                gOv020_Battle.unk0c = 0;
                gOv020_Battle.replay = 0;
                func_ov020_02255098(0xb, gOv020_Battle.slot, 1 - player, -1);
                return 1;
            }
            data_ov020_0227f9cc.actionRunning = 1;
            data_ov020_0227f9cc.battleStepState--;
        } else {
            if (func_ov020_02230db8(player) != 0) {
                if (Ov020_SlotHasEffect(player, 0xb, 0x11ed) != 0) {
                    Ov020_AskYesNo(0xdd);
                    data_ov020_0227f9cc.battleStepState++;
                    return 0;
                }
                switch (data_ov020_0227f9cc.selectedAction - 0xd) {
                case 4:
                    data_ov020_0227f9cc.battleStep = 0xc;
                    data_ov020_0227f9cc.battleStepState = 0;
                    data_ov020_0227f9cc.unk9f4 = 0;
                    return 0;
                case 5:
                    data_ov020_0227f9cc.battleStep = 0xc;
                    data_ov020_0227f9cc.battleStepState = 0;
                    data_ov020_0227f9cc.unk9f4 = 1;
                    return 0;
                }
            }
            data_ov020_0227f9cc.battleStepState++;
            data_ov020_0227f9cc.dialogResult = 0;
            return 0;
        }
        return 0;

    case 3:
        if (data_ov020_0227f9cc.dialogResult != 0) {
            data_ov020_0227f9cc.battleStep = 0xc;
            data_ov020_0227f9cc.battleStepState = 0;
            data_ov020_0227f9cc.unk9f4 = 0;
            return 0;
        }
        Ov020_AskForPhase(func_ov020_02230db8(player) != 0 ? 0x38 : 8);
        data_ov020_0227f9cc.battleStepState++;
        return 0;

    case 4:
        switch (data_ov020_0227f9cc.dialogResult) {
        case 4:
            data_ov020_0227f9cc.battleStep = 0xc;
            data_ov020_0227f9cc.battleStepState = 0;
            data_ov020_0227f9cc.unk9f4 = 0;
            Ov020_QueueRemoveSlotEffect(player, 0xb, 0x11ed, 1);
            return 0;
        case 5:
            data_ov020_0227f9cc.battleStep = 0xc;
            data_ov020_0227f9cc.battleStepState = 0;
            data_ov020_0227f9cc.unk9f4 = 1;
            return 0;
        default:
            data_ov020_0227f9cc.battleStepState = 1;
            return 0;
        }
    }
    return 0;
}
