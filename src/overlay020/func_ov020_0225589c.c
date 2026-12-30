#include "game/ov020_player.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

extern int Ov020_AiCanAffordChainEnergy(int player);
extern int func_ov020_021c9f7c(int player);
extern int func_ov020_021ca054(int player);
extern int func_ov020_02248414(int player, int *setMonster);
extern int func_ov020_02255f60(int player, int handIndex, int setMonster);

int func_ov020_0225589c(void) {
    int player = data_ov020_0228204c.turnPlayer;
    int setMonster;
    int handIndex;

    switch (data_ov020_0227f858.substep) {
    case 0:
        if (!Ov020_AiCanAffordChainEnergy(player) ||
                ((Ov020_GetSlot(player, 11)->flags >> 17) & 1) ||
                (!func_ov020_021c9f7c(player) && !func_ov020_021ca054(player))) {
            data_ov020_0227f858.substep++;
            return 0;
        }
        handIndex = func_ov020_02248414(player, &setMonster);
        if (handIndex > -1) {
            if (func_ov020_02255f60(player, handIndex, setMonster)) {
                data_ov020_0227f858.substep++;
            }
            return 0;
        }
        data_ov020_0227f858.substep++;
        return 0;
    default:
        return 1;
    }
}
