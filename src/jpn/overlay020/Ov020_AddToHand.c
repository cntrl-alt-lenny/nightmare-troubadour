#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsToken(int id);
extern int Card_GetFrame(int id);

void Ov020_AddToHand(int player, const Ov020CardWord *card) {
    u32 *count = &gOv020_HandCounts[player & 1].value;
    Ov020CardWord *end = &gOv020_Duel.players[player & 1].hand[*count];

    if (card->id == 0) {
        return;
    }
    if (Card_IsToken(card->id) != 0) {
        return;
    }
    if (Card_GetFrame(card->id) == 2) {
        Ov020_AddToExtraDeck(card->player, card);
    } else {
        Ov020_CopyCardWord(end, card);
        (*count)++;
    }
}
