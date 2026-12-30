#include "../game/ov020_duel.h"

extern int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);
extern int func_0202a99c(int card);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_HasFaceUpToonWorld(int arg);

int func_ov020_021c2f58(int player, int cardPlayer, int index) {
    Ov020CardWord *cards = gOv020_Duel.players[cardPlayer & 1].removed;
    int id = cards[index].id;

    if (Ov020_PassesRevivalMarkCheck(&cards[index]) == 0) {
        return 0;
    }
    if (func_0202a99c(id) == 0) {
        return 0;
    }
    switch (id) {
    case 0x14fc:
        if (Ov020_CountFaceUpCardsOf(player, 0x1414) == 0) {
            return 0;
        }
        break;
    case 0x1578:
        if ((Ov020_GetSlot(player, 0xb)->flags >> 17) & 1) {
            return 0;
        }
        if (Ov020_SlotHasEffect(player, 0xb, 0x12f3) != 0) {
            return 0;
        }
        break;
    }
    if (Card_IsToon(id) != 0 && Card_IsSpecialSummonOnly(id) != 0) {
        if (Ov020_HasFaceUpToonWorld(player) == 0) {
            return 0;
        }
    }
    return 1;
}
