#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_AiCanAffordChainEnergy(int player);
extern int func_ov020_021c7ec0(int player);
extern int func_ov020_021c7f98(int player);
extern int func_ov020_022462b4(int player, int *setMonster);
extern int func_ov020_02253de4(int player, int handIndex, int setMonster);

int func_ov020_02253720(void) {
    int player = data_ov020_0227fc6c.turnPlayer;
    int setMonster;
    int handIndex;

    switch (data_ov020_0227d478.substep) {
    case 0:
        if (!Ov020_AiCanAffordChainEnergy(player) ||
                ((Ov020_GetSlot(player, 11)->flags >> 17) & 1) ||
                (!func_ov020_021c7ec0(player) && !func_ov020_021c7f98(player))) {
            data_ov020_0227d478.substep++;
            return 0;
        }
        handIndex = func_ov020_022462b4(player, &setMonster);
        if (handIndex > -1) {
            if (func_ov020_02253de4(player, handIndex, setMonster)) {
                data_ov020_0227d478.substep++;
            }
            return 0;
        }
        data_ov020_0227d478.substep++;
        return 0;
    default:
        return 1;
    }
}
