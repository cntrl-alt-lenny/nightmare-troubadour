#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_HasSameName(int first, int second);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void func_ov020_021d9a8c(int player, int cardId, int all, int opposing) {
    Ov020CardWord *extraCard;
    int count;
    u32 i;
    u32 j;
    Ov020CardWord *deckCard;
    Ov020Player *row;

    count = 0;
    i = 0;
    if (i < gOv020_Duel_DeckCount[player & 1].value) {
        row = &gOv020_Duel.players[player & 1];
        deckCard = row->deck;
        do {
            if (Card_HasSameName(deckCard->id, cardId)) {
                if (all == 0 && count != 0) {
                    break;
                }
                count++;
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x32),
                        (u16)((((deckCard->player + (deckCard->index << 1)) & 0xff) << 8) | 0xd),
                        (u16)(opposing ? 1 : 0), 0);
            }
            deckCard++;
            i++;
        } while (i < row->deckCount);
    }
    j = 0;
    if (j < gOv020_ExtraCounts[player & 1].value) {
        row = &gOv020_Duel.players[player & 1];
        extraCard = row->extra;
        do {
            if (Card_HasSameName(extraCard->id, cardId)) {
                if (all == 0 && count != 0) {
                    return;
                }
                count++;
                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x32),
                        (u16)((((extraCard->player + (extraCard->index << 1)) & 0xff) << 8) | 0xc),
                        (u16)(opposing ? 1 : 0), 0);
            }
            extraCard++;
            j++;
        } while (j < row->extraCount);
    }
}
