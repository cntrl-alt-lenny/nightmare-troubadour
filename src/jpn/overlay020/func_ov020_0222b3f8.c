#include "../game/ov020_battle.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueSetDuelFlag(int bit, int value);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int func_ov020_0222b3f8(int player, int setAttackUsed) {
    switch (data_ov020_0227f9cc.requestState) {
    case 0:
        data_ov020_0227f9cc.battleStep = 6;
        data_ov020_0227f9cc.battleStepState = 1;
        Ov020_QueueSetDuelFlag(0, 1);
        if (setAttackUsed != 0) {
            Ov020_QueueCommand((gOv020_Battle.player != 0 ? 0x8000 : 0) | 0x1a, gOv020_Battle.slot, 1, 0);
        }
        gOv020_Battle.shortRoute = 1;
        data_ov020_0227f9cc.requestState++;
        break;
    case 1:
        Ov020_RunBattleStep(player);
        return data_ov020_0227f9cc.battleStep >= 9;
    }
    return 0;
}
