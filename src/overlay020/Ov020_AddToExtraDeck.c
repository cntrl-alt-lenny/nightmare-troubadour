#include "game/ov020_field.h"

void Ov020_AddToExtraDeck(int player, const Ov020CardWord *card) {
    Ov020_CopyCardWord(&DUEL.players[player & 1].extra[DUEL.players[player & 1].extraCount], card);
    DUEL.players[player & 1].extraCount++;
}
