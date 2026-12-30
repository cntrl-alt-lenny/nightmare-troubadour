#include "game/deck_cards.h"
#include "../game/card_data.h"
#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov000_object.h"

extern void func_02007488(void *block, int group);
extern int func_02007534(void);
extern void Runtime_SetRandomSeed(u32 seed);
extern u32 Card_GetId(int index);
extern int Card_IsToken(int id);
extern int Card_IsFusion(int id);
extern int rand(void);
extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int func_0202745c(int id);
extern int Card_HasSameName(int first, int second);
extern void func_02007244(void *block);

static inline void *AllocForGroup(int size, int align, int group) {
    void *block = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, size, align);

    if (block != 0) {
        func_02007488(block, group);
    }
    return block;
}

static inline void FreeBlock(void *block) {
    func_02007244(block);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, block);
}

void func_02012400(DeckCards *deck, u32 seed) {
    int slot, k;
    int total = 1076;
    int lowLevel = 0, nonMonsters = 0, monsterPicked = 0, highPicked = 0, nonMonstersPicked = 0,
        poolSize = 0;
    int *pool = AllocForGroup(total * 4, 4, 0);
    int usedForbidden = 0;
    int gameCleared = func_02007534();
    u32 length, j;
    int i, card, index, limit;

    Runtime_SetRandomSeed(seed);
    deck->count = 0;
    deck->fusionCount = 0;
    deck->sideCount = 0;
    for (i = 1; i < total; i++) {
        card = Card_GetId(i);
        if (Card_IsToken(card)) {
            continue;
        }
        if (!func_02027430(card)) {
            continue;
        }
        if (Card_IsFusion(card)) {
            if (deck->fusionCount < 15) {
                deck->fusion[deck->fusionCount++] = card;
            } else {
                index = (rand() * 16) / 32768;
                if (index < 15) {
                    deck->fusion[index] = card;
                }
            }
        } else {
            if (!Card_IsMonster(card)) {
                nonMonsters++;
            } else if ((int)Card_GetLevel(card) < 5) {
                lowLevel++;
            }
            pool[poolSize++] = card;
        }
    }
    while (deck->count < 40) {
        int card, copies;
        u32 q;
        int equivalent;

        index = (rand() * poolSize) / 32768;
        for (;;) {
            card = pool[index];
            index = (index + 1) % poolSize;
            copies = 0;
            length = deck->count;
            for (j = 0; j < length; j++) {
                copies += (card == deck->cards[j]);
            }
            if (copies >= func_02027430(card)) {
                continue;
            }
            limit = func_0202745c(card);
            if (limit == 0 && gameCleared && !usedForbidden) {
                usedForbidden = 1;
                deck->cards[deck->count++] = card;
                break;
            }
            if (copies >= limit) {
                continue;
            }
            equivalent = 0;
            for (q = 0; q < deck->count; q++) {
                equivalent += Card_HasSameName(card, deck->cards[q]);
            }
            if (equivalent >= 3) {
                continue;
            }
            if (lowLevel >= 20 && nonMonsters >= 20) {
                if ((int)Card_GetLevel(card) >= 5) {
                    if (monsterPicked >= 30 || highPicked >= 4) {
                        continue;
                    }
                    highPicked++;
                    monsterPicked++;
                    deck->cards[deck->count++] = card;
                } else if (Card_IsMonster(card)) {
                    if (monsterPicked >= 30) {
                        continue;
                    }
                    monsterPicked++;
                    deck->cards[deck->count++] = card;
                } else {
                    if (nonMonstersPicked >= 20) {
                        continue;
                    }
                    nonMonstersPicked++;
                    deck->cards[deck->count++] = card;
                }
            } else {
                deck->cards[deck->count++] = card;
            }
            break;
        }
    }
    for (slot = 0; slot < 15; slot++) {
        int copies;

        index = (rand() * poolSize) / 32768;
        for (k = 0; k < poolSize; k++) {
            card = pool[index];
            index = (index + 1) % poolSize;
            copies = 0;
            for (j = 0; j < deck->count; j++) {
                copies += (card == deck->cards[j]);
            }
            for (j = 0; j < deck->sideCount; j++) {
                copies += (card == deck->side[j]);
            }
            if (copies >= func_02027430(card)) {
                continue;
            }
            limit = func_0202745c(card);
            if (limit == 0 && gameCleared && !usedForbidden) {
                usedForbidden = 1;
                deck->side[deck->sideCount++] = card;
                break;
            }
            if (copies >= limit) {
                continue;
            }
            copies = 0;
            for (j = 0; j < deck->count; j++) {
                copies += Card_HasSameName(card, deck->cards[j]);
            }
            for (j = 0; j < deck->sideCount; j++) {
                copies += Card_HasSameName(card, deck->side[j]);
            }
            if (copies >= 3) {
                continue;
            }
            deck->side[deck->sideCount++] = card;
            break;
        }
    }
    FreeBlock(pool);
}
