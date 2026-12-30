#include "../game/ov020_field_counts.h"

int Ov020_CountFaceUpCards(int cardId) {
    return Ov020_CountFaceUpCardsOfExcept(0, cardId, -1) +
            Ov020_CountFaceUpCardsOfExcept(1, cardId, -1);
}
