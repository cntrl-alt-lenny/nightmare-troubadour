#include "../game/ov020_field_selection.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_request_values.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);

extern int func_ov020_02230c4c(int player, int slot);
extern int func_ov020_02246b80(int player, int attackerSlot, int mandatory);
extern void Ov020_CancelAttackSelection(int player, int slot);
extern int Ov020_CanAttackDirectlyWithoutBlockers(int player, int slot);
extern int func_ov020_02233a40(int player);
extern int func_ov020_021ba8e4(int player, int sourceId);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern int func_ov020_021bac78(int player, int slot, int sourceId);
extern int func_ov020_021be914(int player, int slot);
extern int Ov020_CountAttackTargets(int a, int b);
extern int func_ov020_021c23c8(int player, int cardId);
extern void Ov020_RequestCardPrompt(int player, int effectId);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_RequestChooseEffectTarget(int player, int effectId, int value);
extern int func_ov020_02230db8(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_02255098(int kind, int a, int b, int c);
extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);
extern void func_ov020_0222a188(TargetFilter filter);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov020_FilterAttackTarget(int player, int area, int index);

int func_ov020_0222f8d8(int player) {
    int i;
    int target;
    int mandatory;
    int other = 1 - player;

    gOv020_Battle.other = other;

    switch (data_ov020_0227f9cc.battleStepState) {
    case 0:
        if (gOv020_Battle.replay != 0) {
            if (func_ov020_02230c4c(player, gOv020_Battle.slot) == 0) {
                data_ov020_0227f9cc.dialogResult = 1;
            } else if (gOv020_PlayerTypes[player] == 1) {
                data_ov020_0227f9cc.dialogResult = func_ov020_02246b80(player, gOv020_Battle.slot, 0);
            } else {
                Ov020_AskYesNo(0xdf);
            }
        }
        data_ov020_0227f9cc.battleStepState++;
        return 0;

    case 1:
        if (gOv020_Battle.replay != 0 && data_ov020_0227f9cc.dialogResult == 0) {
            Ov020_CancelAttackSelection(player, gOv020_Battle.slot);
            return 0;
        }
        if (Ov020_CanAttackDirectlyWithoutBlockers(player, gOv020_Battle.slot) != 0) {
            gOv020_Battle.direct = 1;
            data_ov020_0227f9cc.battleStepState = 5;
            return 0;
        }
        if (Ov020_IsLastTurnBattle() != 0) {
            target = func_ov020_02233a40(other);
            if (target >= 0) {
                gOv020_Battle.otherSlot = target;
                data_ov020_0227f9cc.battleStepState = 5;
                return 0;
            }
            data_ov020_0227f9cc.battleStep = 1;
            data_ov020_0227f9cc.battleStepState = 0;
            return 0;
        }
        if (Ov020_IsUnaffectedBySpell(player, gOv020_Battle.slot, 1) == 0 &&
                func_ov020_021ba8e4(other, 0x1318) > 0) {
            Ov020_QueueShowActiveCardEffects(other, 0x1318);
            if (func_ov020_021ba8e4(other, 0x1318) == 1) {
                for (i = 0; i < 5; i++) {
                    if (func_ov020_021bac78(other, i, 0x1318) != 0) {
                        break;
                    }
                }
                gOv020_Battle.otherSlot = i;
                data_ov020_0227f9cc.battleStepState = 5;
                return 0;
            }
            data_ov020_0227f9cc.battleStepState = 3;
            return 0;
        }
        switch (func_ov020_021be914(player, gOv020_Battle.slot)) {
        case 2:
            gOv020_Battle.direct = 1;
            data_ov020_0227f9cc.battleStepState = 5;
            return 0;
        case 1:
            if (Ov020_CountAttackTargets(player, gOv020_Battle.slot) != 0) {
                if (func_ov020_021c23c8(other, 0x139c) != 0) {
                    Ov020_QueueShowActiveCardEffects(other, 0x139c);
                    Ov020_RequestCardPrompt(other, 0x139c);
                    data_ov020_0227f9cc.battleStepState = 10;
                    return 0;
                }
                if (Ov020_SlotHasEffect(other, 0xb, 0x177a) != 0) {
                    Ov020_RequestCardPrompt(other, 0x139c);
                    data_ov020_0227f9cc.battleStepState = 10;
                    return 0;
                }
            }
            if (gOv020_PlayerTypes[player] == 1) {
                gOv020_Battle.direct = 1;
                data_ov020_0227f9cc.battleStepState = 5;
                return 0;
            }
            Ov020_AskYesNo(0xe1);
            data_ov020_0227f9cc.battleStepState = 2;
            return 0;
        }
        data_ov020_0227f9cc.battleStepState = 3;
        return 0;

    case 2:
        if (data_ov020_0227f9cc.dialogResult != 0) {
            gOv020_Battle.direct = 1;
            data_ov020_0227f9cc.battleStepState = 5;
            return 0;
        }
        data_ov020_0227f9cc.battleStepState++;
        return 0;

    case 3:
        if (Ov020_CountAttackTargets(player, gOv020_Battle.slot) >= 2) {
            if (func_ov020_021c23c8(other, 0x139c) != 0) {
                Ov020_QueueShowActiveCardEffects(other, 0x139c);
                Ov020_RequestChooseEffectTarget(other, 0x139c, gOv020_Battle.slot);
                data_ov020_0227f9cc.battleStepState = 11;
                return 0;
            }
            if (Ov020_SlotHasEffect(other, 0xb, 0x177a) != 0) {
                Ov020_RequestChooseEffectTarget(other, 0x139c, gOv020_Battle.slot);
                data_ov020_0227f9cc.battleStepState = 11;
                return 0;
            }
        }
        if (gOv020_PlayerTypes[player] == 1) {
            if (gOv020_Battle.replay != 0) {
                mandatory = func_ov020_02230c4c(player, gOv020_Battle.slot) == 0;
            } else {
                mandatory = func_ov020_02230db8(player) == 0;
            }
            if (func_ov020_02246b80(player, gOv020_Battle.slot, mandatory) != 0) {
                if (data_ov020_0227d1d8.unk3c != 0) {
                    gOv020_Battle.direct = 1;
                    data_ov020_0227f9cc.battleStepState = 5;
                    return 0;
                }
                gOv020_Battle.otherSlot = data_ov020_0227d1d8.unk4C;
                Ov020_QueueCommand((player ? 0x8000 : 0) | 0x18, gOv020_Battle.slot,
                        gOv020_Battle.otherSlot, gOv020_Battle.other);
                return 1;
            }
            Ov020_CancelAttackSelection(player, gOv020_Battle.slot);
            return 0;
        }
        func_ov020_02255098(10, 0, 0, 0);
        for (i = 0; i <= 4; i++) {
            if (Ov020_CanAttackMonster(player, gOv020_Battle.slot, other, i, 1) != 0) {
                func_ov020_02255098(7, other, i, 0);
                break;
            }
        }
        if (gOv020_Battle.replay != 0 && func_ov020_02230c4c(player, gOv020_Battle.slot) == 0 &&
                func_ov020_021be914(player, gOv020_Battle.slot) != 1) {
            func_ov020_0222a188(Ov020_FilterAttackTarget);
        } else {
            func_ov020_0222a1bc(Ov020_FilterAttackTarget);
        }
        data_ov020_0227f9cc.battleStepState++;
        return 0;

    case 4:
        if (data_ov020_0227f9cc.selectionDone != 0) {
            if (data_ov020_0227f9cc.selectedAction == 0xb) {
                gOv020_Battle.otherSlot = data_ov020_0227f9cc.selectedArea + data_ov020_0227f9cc.selectedIndex;
                data_ov020_0227f9cc.battleStepState++;
                return 0;
            }
            data_ov020_0227f9cc.battleStepState--;
        } else {
            if (gOv020_Battle.replay != 0) {
                data_ov020_0227f9cc.battleStepState = 0;
                return 0;
            }
            Ov020_CancelAttackSelection(player, gOv020_Battle.slot);
        }
        return 0;

    case 5:
        Ov020_QueueRemoveSlotEffect(other, 0xb, 0x177a, 1);
        if (gOv020_Battle.direct != 0) {
            Ov020_QueueCommand((player ? 0x8000 : 0) | 0x19, gOv020_Battle.slot, 1, 0);
            gOv020_Battle.otherSlot = 5;
            return 1;
        }
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x18, gOv020_Battle.slot,
                gOv020_Battle.otherSlot, gOv020_Battle.other);
        return 1;

    case 10:
        if (data_ov020_022803cc.replyValues[0] != 0) {
            gOv020_Battle.direct = 1;
            data_ov020_0227f9cc.battleStepState = 5;
            return 0;
        }
        Ov020_RequestChooseEffectTarget(other, 0x139c, gOv020_Battle.slot);
        data_ov020_0227f9cc.battleStepState++;
        return 0;

    case 11:
        gOv020_Battle.otherSlot = (data_ov020_022803cc.replyValues[0] >> 8) & 0xff;
        data_ov020_0227f9cc.battleStepState = 5;
        return 0;
    }
    return 1;
}
