#include "../game/ov020_card_search.h"
#include "../game/ov020_shared.h"

extern int Ov020_GetCopyCardId(int copy);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_0223f0ec(void);

void func_ov020_0223ec20(int player, int copy, int slot, int tributeCount) {
    if (slot < 0) {
        return;
    }
    data_ov020_0227d1c0.player = player;
    data_ov020_0227d1c0.slot = slot;
    data_ov020_0227d1c0.faceUp = 1;
    data_ov020_0227d1c0.position = 2;
    if (tributeCount == 0) {
        data_ov020_0227d1c0.count = 0;
    }
    data_ov020_0227d1c0.copy = copy;
    data_ov020_0227d1c0.card = Ov020_GetCopyCardId(copy);
    data_ov020_0227d1c0.unk12_6 = 4;
    data_ov020_0227d1c0.unk4 = 5;
    data_ov020_0227d1c0.unk6 = 0;
    if (Ov020_FindInHand(player, copy) >= 0) {
        Ov020_PayChainEnergyCost(player);
    }
    func_ov020_0223f0ec();
}
