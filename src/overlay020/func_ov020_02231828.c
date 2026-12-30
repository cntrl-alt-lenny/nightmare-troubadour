#include "game/ov020_battle.h"
#include "game/ov020_duel.h"
#include "game/ov020_player_types.h"
#include "game/ov020_request_values.h"
#include "game/ov020_turn_view.h"

typedef int (*TargetFilter)(int player, int area, int index);

extern int func_ov020_021c2248(int player, int slot, int mode);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_02232e70(AttackSnapshot *snapshot);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);
extern int Ov020_AskForCoinChoice(int text);
extern void Ov020_ShowPrompt(int player, int text);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern int func_ov020_02232c54(int player);
extern void Ov020_RequestCoinToss(int player, int slot, int count, int prediction);
extern void Ov020_QueueLoseLifePointsKindThree(int player, int amount);
extern int Ov020_FilterAttackTribute(int player, int area, int index);

int func_ov020_02231828(int player) {
    switch ((u32)data_ov020_0228204c.battleStepState) {
    case 0:
        if (gOv020_Battle.unk0c != 0) {
            return 1;
        }
        if (func_ov020_021c2248(player, gOv020_Battle.slot, 1) == 0) {
            Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x1a, gOv020_Battle.slot, 1, 0);
            data_ov020_0228204c.battleStep = 1;
            return 0;
        }
        func_ov020_02232e70(&data_ov020_0227f9f0);
        gOv020_Battle.unk0c = 1;
        if (~((Ov020_GetSlot(player, gOv020_Battle.slot)->flags >> 1) & 1) &
            (Ov020_GetSlot(player, gOv020_Battle.slot)->faceUp &
             ~((Ov020_GetSlot(player, gOv020_Battle.slot)->flags >> 5) & 1))) {
            switch (Ov020_GetSlot(player, gOv020_Battle.slot)->card.id) {
            case 0x127d:
            case 0x127e:
            case 0x127f:
            case 0x12a5:
                Ov020_QueueLoseLifePointsAsCost(player, 500);
                return 1;
            case 0x11cd:
                Ov020_QueueLoseLifePointsAsCost(player, 1000);
                return 1;
            case 0x128f:
            case 0x12a0:
                data_ov020_0228204c.battleStepState = 100;
                return 0;
            case 0x1115:
                if (gOv020_PlayerTypes[player] == 1) {
                    data_ov020_0228204c.dialogResult = 0;
                } else {
                    Ov020_AskForCoinChoice(0x38);
                }
                data_ov020_0228204c.battleStepState = 200;
                return 0;
            }
        }
        return 1;
    case 100:
        Ov020_ShowPrompt(player, 0xe0);
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(player, 1, Ov020_FilterAttackTribute);
        } else {
            func_ov020_0222c5a4(Ov020_FilterAttackTribute);
        }
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 101:
        if (data_ov020_0228204c.selectionDone != 0 && data_ov020_0228204c.selectedAction == 0xb) {
            Ov020_TributeOwnSlot(data_ov020_0228204c.selectedPlayer,
                    data_ov020_0228204c.selectedArea + data_ov020_0228204c.selectedIndex);
            data_ov020_0228204c.battleStepState++;
            return 0;
        }
        data_ov020_0228204c.battleStepState--;
        return 0;
    case 102:
        return func_ov020_02232c54(player) == 0;
    case 200:
        Ov020_RequestCoinToss(player, gOv020_Battle.slot, 1, data_ov020_0228204c.dialogResult == 0);
        data_ov020_0228204c.battleStepState++;
        return 0;
    case 201:
        if (data_ov020_02282a4c.replyValues[1] == 0) {
            Ov020_QueueLoseLifePointsKindThree(player, gOv020_Duel.players[player & 1].lifePoints >> 1);
        }
        return 1;
    }
    return 1;
}
