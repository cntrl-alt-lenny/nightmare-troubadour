#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_AiCanAffordChainEnergy(int player);
extern int func_ov020_021c7ec0(int player);
extern int func_ov020_021c7f98(int player);
extern int func_ov020_021c26c0(int player, int cardId, int exceptSlot);
extern int func_ov020_02253bb0(int player);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);
extern int func_ov020_02246b30(int player, int arg1);
extern int func_ov020_02246e48(int player);
extern int func_ov020_02253de4(int player, int handIndex, int setMonster);
extern int Ov020_AiCompareBoards(int player);
extern int func_ov020_0224ec14(int player);
extern int func_ov020_0224f4f8(int player);
extern int func_ov020_022462b4(int player, int *setMonster);

int func_ov020_02253830(void) {
    int player = data_ov020_0227fc6c.turnPlayer;
    int setMonster;
    int handIndex;
    int result;

    switch (data_ov020_0227d478.substep) {
    case 0:
        if (data_ov020_0227fc6c.turnCount == 0) {
            return 1;
        }
        if (((Ov020_GetSlot(player, 11)->flags >> 17) & 1) ||
                !Ov020_AiCanAffordChainEnergy(player) ||
                (!func_ov020_021c7ec0(player) && !func_ov020_021c7f98(player)) ||
                func_ov020_021c26c0(1 - player, 0x1102, -1) > 0) {
            data_ov020_0227d478.substep++;
            return 0;
        }
        if (func_ov020_02253bb0(player)) {
            return 0;
        }
        if (func_ov020_021c7ec0(player)) {
            handIndex = -1;
            if (Ov020_AiFindPreferredTribute(player, 1) >= 0) {
                handIndex = func_ov020_02246b30(player, 1);
            } else if (func_ov020_02246e48(player)) {
                handIndex = func_ov020_02246b30(player, 0);
            }
            if (handIndex == -1) {
                handIndex = func_ov020_02246b30(player, -1);
            }
            if (handIndex >= 0) {
                if (func_ov020_02253de4(player, handIndex, 0) == 0) {
                    return 0;
                }
            }
        }
        data_ov020_0227d478.substep++;
        return 0;
    case 1:
        if (Ov020_AiCompareBoards(player) >= 0) {
            if (func_ov020_02246e48(player)) {
                return 1;
            }
        }
        data_ov020_0227d478.substep++;
        data_ov020_0227d478.unk8 = 0;
        return 0;
    case 2:
        if (func_ov020_0224ec14(player)) {
            data_ov020_0227d478.substep = 0;
            return 0;
        }
        data_ov020_0227d478.substep++;
        return 0;
    case 3:
        if (func_ov020_0224f4f8(player)) {
            data_ov020_0227d478.substep = 0;
            return 0;
        }
        data_ov020_0227d478.substep++;
        return 0;
    case 4:
        if (!Ov020_AiCanAffordChainEnergy(player) ||
                ((Ov020_GetSlot(player, 11)->flags >> 17) & 1) ||
                (!func_ov020_021c7ec0(player) && !func_ov020_021c7f98(player))) {
            data_ov020_0227d478.substep++;
            return 0;
        }
        handIndex = func_ov020_022462b4(player, &setMonster);
        if (handIndex >= 0 && setMonster == 0) {
            result = func_ov020_02253de4(player, handIndex, 0);
            if (result == 0) {
                return 0;
            }
            if (result > 0) {
                data_ov020_0227d478.substep = 1;
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
