#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern u32 Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForBookOfLife(int player, int unusedCard, int opposingGrave) {
    if (opposingGrave == 0) {
        u32 i = 0;

        if (gOv020_Duel_GraveCount[player & 1].value > i) {
            do {
                if (Card_GetType(gOv020_Duel.players[player & 1].grave[i].id) == 2 &&
                        Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov020_AddToCardList(player, 0xe, i);
                }
                i++;
            } while (i < gOv020_Duel.players[player & 1].graveCount);
        }
    } else {
        Ov020CardWord *card;
        int other = 1 - player;
        Ov020Player *owner;
        u32 i = 0;

        if (gOv020_Duel_GraveCount[other & 1].value > i) {
            owner = &gOv020_Duel.players[other & 1];
            card = owner->grave;
            do {
                if (Card_IsMonster(card->id) != 0) {
                    Ov020_AddToCardList(other, 0xe, i);
                }
                i++;
                card++;
            } while (i < owner->graveCount);
        }
    }
}
