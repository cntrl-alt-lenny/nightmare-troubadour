#include "game/ov020_shared.h"

extern Ov020Summon data_ov020_0227f840;
extern int func_ov020_021bdbe4(int copy);
extern int func_ov020_021bdc34(int player, int copy);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_022414d4(void);

void func_ov020_02241008(int player, int copy, int slot, int tributeCount) {
    if (slot < 0) {
        return;
    }
    data_ov020_0227f840.player = player;
    data_ov020_0227f840.slot = slot;
    data_ov020_0227f840.faceUp = 1;
    data_ov020_0227f840.position = 2;
    if (tributeCount == 0) {
        data_ov020_0227f840.count = 0;
    }
    data_ov020_0227f840.copy = copy;
    data_ov020_0227f840.card = func_ov020_021bdbe4(copy);
    data_ov020_0227f840.unk12_6 = 4;
    data_ov020_0227f840.unk4 = 5;
    data_ov020_0227f840.unk6 = 0;
    if (func_ov020_021bdc34(player, copy) >= 0) {
        Ov020_PayChainEnergyCost(player);
    }
    func_ov020_022414d4();
}
