#include "../game/ov020_shared.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_GetCopyCardId(int copy);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_0223f0ec(void);

void func_ov020_0223ef84(int player, int copy, int slot, int tributeCount, int summonFaceUp) {
    if (slot < 0) {
        return;
    }
    data_ov020_0227d1c0.player = player;
    data_ov020_0227d1c0.slot = slot;
    if (summonFaceUp != 0) {
        data_ov020_0227d1c0.faceUp = 1;
        data_ov020_0227d1c0.position = 0;
    } else {
        data_ov020_0227d1c0.faceUp = 0;
        data_ov020_0227d1c0.position = 1;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        data_ov020_0227d1c0.faceUp = 1;
    }
    if (tributeCount == 0) {
        data_ov020_0227d1c0.count = 0;
    }
    data_ov020_0227d1c0.copy = copy;
    data_ov020_0227d1c0.card = Ov020_GetCopyCardId(copy);
    data_ov020_0227d1c0.unk12_6 = 1;
    data_ov020_0227d1c0.unk4 = 2;
    data_ov020_0227d1c0.unk6 = 0;
    if (data_ov020_0227d1c0.count != 0) {
        data_ov020_0227d1c0.unk4 |= 1;
    }
    Ov020_PayChainEnergyCost(player);
    func_ov020_0223f0ec();
}
