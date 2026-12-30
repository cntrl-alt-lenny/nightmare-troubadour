#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int Ov020_CanPlayHandOrSetCard(Ov020Effect *effect, Ov020Effect *other);

int func_ov020_021ede14(int player, int index, Ov020Effect *other) {
    Ov020Effect card = {0};

    card.id = gOv020_Duel.players[player & 1].hand[index].id;
    card.player = (u16)player;
    card.slot = 11;
    card.swapPlayer = 0;
    card.copy = (u16)(gOv020_Duel.players[player & 1].hand[index].player +
        gOv020_Duel.players[player & 1].hand[index].index * 2);
    return Ov020_CanPlayHandOrSetCard(&card, other);
}
