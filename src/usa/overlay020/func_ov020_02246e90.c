#include "../game/ov020_player.h"
#include "../game/ov020_shared.h"

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_02247264(int player, int arg1);

int func_ov020_02246e90(int player) {
    int total = 0;
    int i;

    data_ov020_0227d478.unk14 = 0;
    data_ov020_0227d478.unk18 = 0;
    for (i = 0; i < 5; i++) {
        Ov020_GetSlot(player, i)->flags &= ~0x200000;
        Ov020_GetSlot(player, i)->flags &= ~0x400000;
    }
    if (Ov020_CanStillEnterBattlePhase(player) != 0) {
        while (func_ov020_02247264(player, 0) != 0) {
            Ov020_GetSlot(player, data_ov020_0227d478.unk48)->flags |=
                1 << (((Ov020_GetSlot(player, data_ov020_0227d478.unk48)->flags >> 21) & 1) ? 22 : 21);
            if (data_ov020_0227d478.unk50 != 0) {
                Ov020_GetSlot(player, data_ov020_0227d478.unk48)->card.id = 0;
                data_ov020_0227d478.unk14++;
            }
            if (data_ov020_0227d478.unk54 != 0) {
                Ov020_GetSlot(1 - player, data_ov020_0227d478.unk4C)->card.id = 0;
                data_ov020_0227d478.unk18++;
            }
            total += data_ov020_0227d478.unk5C;
        }
    }
    return total;
}
