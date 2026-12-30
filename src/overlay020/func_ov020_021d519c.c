#include "game/ov020_duel.h"

extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern u32 Card_GetType(int id);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

void func_ov020_021d519c(int player, int index) {
    Ov020CardWord *cards = gOv020_Duel.players[player & 1].hand;

    func_ov020_021d4d9c(player, &cards[index], 0);
    if (Card_GetType(cards[index].id) == 1) {
        Ov020_QueueAddPlayerEffect(player, 0x14e2, 2, 0);
    }
}
