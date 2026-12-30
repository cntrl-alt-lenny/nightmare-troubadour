#include "game/ov020_shared.h"

extern Ov020Summon data_ov020_0227f840;
extern int Ov020_CountActiveCards(int id);
extern int func_ov020_021bdbe4(int copy);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_022414d4(void);

void func_ov020_0224136c(int player, int copy, int slot, int tributeCount, int summonFaceUp) {
    if (slot < 0) {
        return;
    }
    data_ov020_0227f840.player = player;
    data_ov020_0227f840.slot = slot;
    if (summonFaceUp != 0) {
        data_ov020_0227f840.faceUp = 1;
        data_ov020_0227f840.position = 0;
    } else {
        data_ov020_0227f840.faceUp = 0;
        data_ov020_0227f840.position = 1;
    }
    if (Ov020_CountActiveCards(0x135d) != 0) {
        data_ov020_0227f840.faceUp = 1;
    }
    if (tributeCount == 0) {
        data_ov020_0227f840.count = 0;
    }
    data_ov020_0227f840.copy = copy;
    data_ov020_0227f840.card = func_ov020_021bdbe4(copy);
    data_ov020_0227f840.unk12_6 = 1;
    data_ov020_0227f840.unk4 = 2;
    data_ov020_0227f840.unk6 = 0;
    if (data_ov020_0227f840.count != 0) {
        data_ov020_0227f840.unk4 |= 1;
    }
    Ov020_PayChainEnergyCost(player);
    func_ov020_022414d4();
}
