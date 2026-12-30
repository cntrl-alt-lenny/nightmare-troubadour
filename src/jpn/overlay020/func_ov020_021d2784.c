#include "../game/ov020_card_word.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Card_IsFusion(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueShowHandCard(int player, int copy);

int func_ov020_021d2784(Ov020Effect *effect, int player, Ov020CardWord *card) {
    if (Ov020_FindInRemoved(player, card->player + (card->index << 1)) >= 0) {
        int opposing = effect->player != player ? 1 : 0;
        u32 count = gOv020_HandCounts[player & 1].value;
        int area = Card_IsFusion(card->id) ? 12 : 11;

        int copy = card->player + (card->index << 1);

        Ov020_QueueCommand(0x3e, (u16)(((copy & 0xff) << 6) | ((player & 1) | 0x1e)),
                (u16)((player & 1) | ((area & 0x1f) << 1) | ((u8)count << 6)), (u16)opposing);
        if (Card_IsFusion(card->id) == 0) {
            Ov020_QueueShowHandCard(effect->player, card->player + (card->index << 1));
        }
        return 1;
    }
    return 0;
}
