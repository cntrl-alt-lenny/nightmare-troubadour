#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsToken(int id);

void func_ov020_021c3b54(const Ov020CardWord *card) {
    Ov020CardWord *dst;
    u32 *count;
    int player = card->player & 1;

    count = &gOv020_Duel_GraveCount[player].value;
    dst = &gOv020_Duel.players[player].grave[*count];

    if (card->id == 0) {
        return;
    }
    if (Card_IsToken(card->id) != 0) {
        return;
    }
    Ov020_CopyCardWord(dst, card);
    (*count)++;
}
