#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_fields.h"

extern int Card_HasSameName(int first, int second);
extern void Ov020_DestroyDeckCard(int player, int index, int opposing);
extern void Ov020_DestroyExtraDeckCard(int player, int index, int opposing);
extern int Card_IsFusion(int id);
extern void Ov020_QueueWait(int threshold);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveChainDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = (u8)Ov020_GetTargetSlot(effect, 0);
    int cardId = Ov020_GetCopyCardId(effect->packedTargets[0].copy);
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
    case 0x7f:
        for (i = gOv020_HandCounts[player & 1].value - 1; i >= 0; i--) {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].hand[i].id, cardId)) {
                Ov020_DestroyHandCard(player, i, Ov020_GetCardWord(player, 0xb, i), player != effect->player);
            }
        }
        return 0x7e;
    case 0x7e:
        for (i = gOv020_Duel_DeckCount[player & 1].value - 1; i >= 0; i--) {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].deck[i].id, cardId)) {
                Ov020_DestroyDeckCard(player, i, player != effect->player);
            }
        }
        for (i = gOv020_ExtraCounts[player & 1].value - 1; i >= 0; i--) {
            if (Card_HasSameName(gOv020_Duel.players[player & 1].extra[i].id, cardId)) {
                Ov020_DestroyExtraDeckCard(player, i, player != effect->player);
            }
        }
        return 0x7d;
    case 0x7d:
        if (!Card_IsFusion(cardId)) {
            Ov020_QueueWait(15);
            Ov020_QueueDeckShuffle(player);
        }
        return 0x78;
    }
    return 0;
}
