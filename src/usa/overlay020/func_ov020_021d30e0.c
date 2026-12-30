#include "../game/ov020_slot_effects.h"
#include "../game/ov020_duel.h"

extern void func_ov020_021d2ce0(int player, Ov020CardWord *card, int a);
extern u32 Card_GetType(int id);

void func_ov020_021d30e0(int player, int index) {
    Ov020CardWord *cards = gOv020_Duel.players[player & 1].hand;

    func_ov020_021d2ce0(player, &cards[index], 0);
    if (Card_GetType(cards[index].id) == 1) {
        Ov020_QueueAddPlayerEffect(player, 0x14e2, 2, 0);
    }
}
