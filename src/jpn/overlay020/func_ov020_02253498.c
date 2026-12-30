#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_AiCanAffordChainEnergy(int player);
extern int func_ov020_021c7d7c(int player);
extern int func_ov020_021c7e54(int player);
extern int func_ov020_0224602c(int player, int *setMonster);
extern int func_ov020_02253b5c(int player, int handIndex, int setMonster);

int func_ov020_02253498(void) {
    int player = data_ov020_0227f9cc.turnPlayer;
    int setMonster;
    int handIndex;

    switch (data_ov020_0227d1d8.substep) {
    case 0:
        if (!Ov020_AiCanAffordChainEnergy(player) ||
                ((Ov020_GetSlot(player, 11)->flags >> 17) & 1) ||
                (!func_ov020_021c7d7c(player) && !func_ov020_021c7e54(player))) {
            data_ov020_0227d1d8.substep++;
            return 0;
        }
        handIndex = func_ov020_0224602c(player, &setMonster);
        if (handIndex > -1) {
            if (func_ov020_02253b5c(player, handIndex, setMonster)) {
                data_ov020_0227d1d8.substep++;
            }
            return 0;
        }
        data_ov020_0227d1d8.substep++;
        return 0;
    default:
        return 1;
    }
}
