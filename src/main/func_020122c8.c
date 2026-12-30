typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 count;
    u32 sideCount;
    u32 fusionCount;
    u16 cards[80];
    u16 side[15];
    u16 fusion[15];
} DeckCards;

extern int func_02007610(void);
extern u8 func_020275d8(int id);
extern int func_02027604(int id);

int func_020122c8(DeckCards *deck) {
    int total = deck->sideCount + (deck->count + deck->fusionCount);
    int remaining = total;
    int cleared = func_02007610();
    u32 i, j;
    int card, owned, copies;
    int sideCard, sideOwned, sideCopies;
    u32 k;
    int fusionCard, fusionOwned, fusionCopies;
    u32 l;

    for (i = 0; i < deck->count; i++) {
        card = deck->cards[i];
        if (card != 0) {
            owned = func_020275d8(card);
            copies = 1;
            if (owned < 1 || (cleared == 0 && func_02027604(card) == 0)) {
                deck->cards[i] = 0;
                remaining--;
            }
            for (j = i + 1; j < deck->count; j++) {
                if (card == deck->cards[j]) {
                    copies++;
                    if (copies > owned) {
                        deck->cards[j] = 0;
                        remaining--;
                    }
                }
            }
            for (j = 0; j < deck->sideCount; j++) {
                if (card == deck->side[j]) {
                    copies++;
                    if (copies > owned) {
                        deck->side[j] = 0;
                        remaining--;
                    }
                }
            }
        }
    }
    for (k = 0; k < deck->sideCount; k++) {
        sideCard = deck->side[k];
        if (sideCard != 0) {
            sideOwned = func_020275d8(sideCard);
            sideCopies = 1;
            if (sideOwned < 1 || (cleared == 0 && func_02027604(sideCard) == 0)) {
                deck->side[k] = 0;
                remaining--;
            }
            for (j = k + 1; j < deck->sideCount; j++) {
                if (sideCard == deck->side[j]) {
                    sideCopies++;
                    if (sideCopies > sideOwned) {
                        deck->side[j] = 0;
                        remaining--;
                    }
                }
            }
        }
    }
    for (l = 0; l < deck->fusionCount; l++) {
        fusionCard = deck->fusion[l];
        if (fusionCard != 0) {
            fusionOwned = func_020275d8(fusionCard);
            fusionCopies = 1;
            if (fusionOwned < 1 || (cleared == 0 && func_02027604(fusionCard) == 0)) {
                deck->fusion[l] = 0;
                remaining--;
            }
            for (j = l + 1; j < deck->fusionCount; j++) {
                if (fusionCard == deck->fusion[j]) {
                    fusionCopies++;
                    if (fusionCopies > fusionOwned) {
                        deck->fusion[j] = 0;
                        remaining--;
                    }
                }
            }
        }
    }
    if (remaining != 0 && remaining * 100 / total == 0) {
        return 1;
    }
    return remaining * 100 / total;
}
