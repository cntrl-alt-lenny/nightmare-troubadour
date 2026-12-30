#include "game/ov020_areas.h"
#include "../game/ov020_board.h"
#include "../game/ov020_field.h"
#include "../game/ov020_slot_stats.h"

void Ov020_RefreshHandView(Ov020HandView *hand, int index, int clearRevealed) {
    int i;
    int requested = index;
    Ov020BoardCard *entry;
    Ov020BoardLocation location;
    int handIndex;
    int cardId;
    unsigned short faceUp;

    index = hand->count - HAND_WINDOW;
    if (requested <= index) {
        index = requested;
    }
    if (index <= 0) {
        index = 0;
    }
    if (clearRevealed) {
        int j;
        for (j = 0; j < 4; j++) {
            hand->revealed[j] = 0;
        }
    }
    for (i = 0; i < HAND_WINDOW; i++) {
        entry = &hand->cards[i];
        if (index + i >= hand->count) {
            entry->active = 0;
        } else {
            cardId = DUEL.players[hand->player & 1].hand[index + i].id;
            handIndex = index + i;
            faceUp = Ov020_IsCardVisible(hand->player, HAND, handIndex) ||
                    ((hand->revealed[(unsigned int)handIndex >> 5] >> (handIndex & 31)) & 1);
            location.player = (unsigned short)hand->player;
            location.area = HAND;
            location.index = (unsigned short)handIndex;
            location.faceUp = faceUp;
            location.battlePosition = 0;
            Ov020_InitBoardCard(entry, cardId, &location);
        }
    }
    hand->first = index;
}
