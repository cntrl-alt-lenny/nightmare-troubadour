#include "../game/ov020_duel.h"

extern int Card_IsMonster(int id);
extern int Ov020_CardHasAttribute(int id, int attribute);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void func_ov020_02221540(int player, int unused, int idx) {
    int id = gOv020_Duel.players[player & 1].hand[idx].id;

    if (Card_IsMonster(id) != 0) {
        if (Ov020_CardHasAttribute(id, 1) != 0) {
            Ov020_AddToCardList(player, 11, idx);
        }
    }
}
