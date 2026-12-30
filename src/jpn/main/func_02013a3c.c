#include "game/deck_cards.h"
typedef unsigned short u16;
typedef unsigned int u32;

extern DeckCards data_02095ca0;

int func_02013a3c(int id) {
    u32 i;
    int count = 0;
    DeckCards *deck = &data_02095ca0;

    for (i = 0; i < deck->count; i++) {
        if (id == deck->cards[i]) {
            count++;
        }
    }
    for (i = 0; i < deck->sideCount; i++) {
        if (id == deck->side[i]) {
            count++;
        }
    }
    for (i = 0; i < deck->fusionCount; i++) {
        if (id == deck->fusion[i]) {
            count++;
        }
    }
    return count;
}
