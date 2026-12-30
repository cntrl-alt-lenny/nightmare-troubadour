#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CanSpecialSummonFromGrave(int player, int owner, int idx);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForOtherGraveSkullServants(int player, int unused, int card) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].value > i) {
        do {
            if ((gOv020_Duel.players[player & 1].grave[i].id == 0xfbe ||
                    gOv020_Duel.players[player & 1].grave[i].id == 0x18c5) &&
                    card != gOv020_Duel.players[player & 1].grave[i].player +
                            gOv020_Duel.players[player & 1].grave[i].index * 2 &&
                    Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel.players[player & 1].graveCount);
    }
}
