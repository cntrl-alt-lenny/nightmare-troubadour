#include "game/ov020_effect.h"
#include "game/ov020_player_fields.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

extern int Ov020_GetGravePositionByWord(int player, Unk_Card *card);
extern int Card_IsFusion(int id);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueShowHandCard(int player, int copy);

int func_ov020_021d48dc(Ov020Effect *effect, int player, Unk_Card *card) {
    if (Ov020_GetGravePositionByWord(player, card) != 0) {
        int opposing;
        u32 count;
        int other;
        int area;
        int copy;

        other = 1 - player;
        opposing = effect->player != other ? 1 : 0;
        count = gOv020_HandCounts[other & 1].value;
        area = Card_IsFusion(card->id) ? 12 : 11;
        copy = card->player + (card->index << 1);

        Ov020_QueueCommand(0x3e, (u16)(((copy & 0xff) << 6) | ((player & 1) | 0x1c)),
                (u16)((other & 1) | ((area & 0x1f) << 1) | ((u8)count << 6)), (u16)opposing);
        if (Card_IsFusion(card->id) == 0) {
            Ov020_QueueShowHandCard(other, card->player + (card->index << 1));
        }
        return 1;
    }
    return 0;
}
