#include "game/ov020_chain_state.h"
#include "game/ov020_list.h"
#include "game/ov020_list_actions.h"
#include "game/ov020_player.h"

extern int Ov020_FindFreeSpellZone(int player);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021b9d8c(int index);
extern void Ov020_ShowPrompt(int player, int text);
extern int func_ov020_021b9e3c(void);
extern void Ov020_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov020_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp,
                                int battlePosition);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern int Ov020_PlaceDeckCardByName(int player, u16 card, int slot);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveDestinyBoard(Ov020Effect *effect) {
    int player = effect->player;
    int slot = effect->slot;
    int freeSlot = Ov020_FindFreeSpellZone(player);
    int placed = Ov020_GetSlot(player, slot)->counter;
    int messageId;
    int copy;
    u32 i;
    int inHand;
    int inDeck;
    Ov020CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                            Ov020_GetSlot(effect->player, effect->slot)->card.index * 2) {
        return 0;
    }
    if (effect->category == 0) {
        Ov020_QueueCommand((effect->player ? 0x8000 : 0) | 0x5d, 0, effect->slot, 0);
        return 0;
    }
    switch (placed) {
    case 0:
        messageId = 0x1497;
        break;
    case 1:
        messageId = 0x1498;
        break;
    case 2:
        messageId = 0x1499;
        break;
    case 3:
        messageId = 0x149a;
        break;
    default:
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountListableCards(effect->player, effect->id, messageId) == 0) {
            return 0;
        }
        inHand = 0;
        inDeck = 0;
        for (i = 0; i < gOv020_CardList.count; i++) {
            if (func_ov020_021b9d8c(i) == 0xb) {
                inHand = 1;
            } else {
                inDeck = 1;
            }
        }
        if (inHand && inDeck) {
            Ov020_ShowPrompt(player, 0xf6);
            return 0x7f;
        }
        gOv020_CardList.chosen = 0;
        return 0x7e;
    case 0x7f:
        Ov020_OpenCardList(effect->player, 6, effect->id, messageId);
        return 0x7e;
    case 0x7e:
        switch (func_ov020_021b9e3c()) {
        case 0xb:
            return 0x7d;
        case 0xd:
            return 0x7c;
        default:
            return 0;
        }
    case 0x7d:
        card = Ov020_GetChosenListCard();
        copy = card->player + Ov020_GetChosenListCard()->index * 2;
        Ov020_QueueSetSlotCounter(player, slot, placed + 1);
        Ov020_QueueMoveCopyToSlot(player, 0xb, copy, player, freeSlot, 1, 0);
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x5d, placed + 1, freeSlot, 0);
        if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379, copy)) {
            Ov020_QueueShowCardEffect(player, 0x1379);
            Ov020_DealEffectDamage(effect, player, 2000);
        }
        return 0;
    case 0x7c:
        Ov020_QueueSetSlotCounter(player, slot, placed + 1);
        Ov020_PlaceDeckCardByName(player, messageId, freeSlot);
        Ov020_QueueCommand((player ? 0x8000 : 0) | 0x5d, placed + 1, freeSlot, 0);
        Ov020_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
