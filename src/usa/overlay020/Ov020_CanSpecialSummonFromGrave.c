#include "../game/ov020_duel.h"

extern int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);
extern int func_0202a99c(int card);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_HasFaceUpToonWorld(int arg);

int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex) {
    Ov020CardWord *grave = gOv020_Duel.players[gravePlayer & 1].grave;
    int id = grave[graveIndex].id;

    if (Ov020_PassesRevivalMarkCheck(&grave[graveIndex]) == 0) {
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
        if ((Ov020_GetSlot(player, 11)->flags >> 17) & 1) {
            return 0;
        }
        if (Ov020_SlotHasEffect(player, 11, 0x12f3) != 0) {
            return 0;
        }
        break;
    case 0x14b5:
    case 0x1571:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        return 0;
    }
    if (Card_IsToon(id) != 0 && Card_IsSpecialSummonOnly(id) != 0 && Ov020_HasFaceUpToonWorld(player) == 0) {
        return 0;
    }
    return 1;
}
