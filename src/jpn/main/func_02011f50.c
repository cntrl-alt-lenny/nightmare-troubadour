#include "game/deck_cards.h"

extern int func_020120c0(DeckCards *deck);

int func_02011f50(DeckCards *deck) {
    int i, j;
    int result = func_020120c0(deck);

    for (i = 0; i < deck->count; i++) {
        if (!deck->cards[i]) {
            for (j = i + 1; j < deck->count; j++) {
                if (deck->cards[j]) {
                    deck->cards[i] = deck->cards[j];
                    deck->cards[j] = 0;
                    break;
                }
            }
            if (j == deck->count) {
                break;
            }
        }
    }
    deck->count = i;

    for (i = 0; i < deck->sideCount; i++) {
        if (!deck->side[i]) {
            for (j = i + 1; j < deck->sideCount; j++) {
                if (deck->side[j]) {
                    deck->side[i] = deck->side[j];
                    deck->side[j] = 0;
                    break;
                }
            }
            if (j == deck->sideCount) {
                break;
            }
        }
    }
    deck->sideCount = i;

    for (i = 0; i < deck->fusionCount; i++) {
        if (!deck->fusion[i]) {
            for (j = i + 1; j < deck->fusionCount; j++) {
                if (deck->fusion[j]) {
                    deck->fusion[i] = deck->fusion[j];
                    deck->fusion[j] = 0;
                    break;
                }
            }
            if (j == deck->fusionCount) {
                break;
            }
        }
    }
    deck->fusionCount = i;
    return result;
}
