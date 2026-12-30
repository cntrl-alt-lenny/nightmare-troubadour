#include "game/ov020_player_fields.h"
#include "game/ov020_field.h"

extern int Ov020_CountActiveCards(int id);
extern void func_ov020_021dbb48(int player, int cardId, int all, int opposing);
extern int Card_HasSameName(int first, int second);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void func_ov020_021ddbbc(int player, int area, u16 cardId, int index);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern void func_ov020_0222a378(int side, int count);
extern void func_ov020_02220e5c(int event, u32 details);

void func_ov020_021dbd6c(int player, int cardId, int all, int opposing) {
    int offset;
    int i;
    int count = 0;
    Ov020CardWord *card;
    Ov020Player *state;

    if (Ov020_CountActiveCards(0x1332)) {
        func_ov020_021dbb48(player, cardId, all, opposing);
        return;
    }

    offset = (player & 1) * (int)sizeof(Ov020Player);
    i = 0;
    if (i < ((Ov020PlayerWord *)((char *)gOv020_Duel_DeckCount + offset))->value) {
        state = (Ov020Player *)((char *)DUEL.players + offset);
        card = state->deck;
        do {
            if (Card_HasSameName(card->id, cardId) && (card->player ^ player) == 0) {
                int copy;

                if (!all && count) {
                    break;
                }
                count++;
                copy = card->player + (card->index << 1);
                Ov020_QueueCommand(0x3e, (u16)((player & 1) | 0x1a | ((copy & 0xff) << 6)),
                        (u16)((player & 1) | 0x5c), (u16)(opposing ? 1 : 0));
                switch (cardId) {
                case 0x14a5:
                case 0x16f9:
                    func_ov020_021ddbbc(card->player, 0xe, (u16)card->id, (u16)COPY_AT(card));
                    Ov020_QueueAddPlayerEffect(card->player, cardId, 1, (u16)COPY_AT(card));
                    break;
                case 0x106d:
                case 0x1653:
                case 0x1655:
                    if (!opposing) {
                        break;
                    }
                    /* fall through */
                case 0x1185:
                case 0x12a2:
                case 0x1309:
                case 0x13e3:
                case 0x1687:
                case 0x16f5:
                    func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | 0x384e0000 |
                            (cardId & 0xffff), (u16)COPY_AT(card), 0);
                    break;
                }
            }
            card++;
            i++;
        } while (i < state->deckCount);
    }

    i = 0;
    if (i < ((Ov020PlayerWord *)((char *)gOv020_ExtraCounts + offset))->value) {
        state = (Ov020Player *)((char *)DUEL.players + offset);
        do {
            if (Card_HasSameName(state->extra[i].id, cardId)) {
                int copy;

                if (!all && count) {
                    break;
                }
                count++;
                copy = state->extra[i].player + (state->extra[i].index << 1);
                Ov020_QueueCommand(0x3e, (u16)((player & 1) | 0x18 | ((copy & 0xff) << 6)),
                        (u16)((player & 1) | 0x5c), (u16)(opposing ? 1 : 0));
            }
            i++;
        } while (i < DUEL.players[player & 1].extraCount);
    }
    func_ov020_0222a378(player, count);
    func_ov020_02220e5c(0x1c, 0);
}
