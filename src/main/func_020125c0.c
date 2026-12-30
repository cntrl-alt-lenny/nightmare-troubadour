#include "game/ov000_object.h"

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkc[80];
    u16 unkac[15];
    u16 unkca[15];
} DeckCards;

extern HeapInfo data_02096f64;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern int func_02007610(void);
extern void Runtime_SetRandomSeed(u32 seed);
extern u32 Card_GetId(int index);
extern int Card_IsToken(int id);
extern u8 func_020275d8(int id);
extern int Card_IsRitualMonster(int id);
extern int rand(void);
extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int func_02027604(int id);
extern int Card_HasSameName(int first, int second);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void *AllocForGroup(int size, int align, int group) {
    void *block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, align);

    if (block != 0) {
        func_02007564(block, group);
    }
    return block;
}

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

void func_020125c0(DeckCards *deck, u32 seed) {
    int slot, k;
    int total = 1076;
    int lowLevel = 0, nonMonsters = 0, monsterPicked = 0, highPicked = 0, nonMonstersPicked = 0,
        poolSize = 0;
    int *pool = AllocForGroup(total * 4, 4, 0);
    int usedForbidden = 0;
    int gameCleared = func_02007610();
    u32 length, j;
    int i, card, index, limit;

    Runtime_SetRandomSeed(seed);
    deck->unk0 = 0;
    deck->unk8 = 0;
    deck->unk4 = 0;
    for (i = 1; i < total; i++) {
        card = Card_GetId(i);
        if (Card_IsToken(card)) {
            continue;
        }
        if (!func_020275d8(card)) {
            continue;
        }
        if (Card_IsRitualMonster(card)) {
            if (deck->unk8 < 15) {
                deck->unkca[deck->unk8++] = card;
            } else {
                index = (rand() * 16) / 32768;
                if (index < 15) {
                    deck->unkca[index] = card;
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
    while (deck->unk0 < 40) {
        int card, copies;
        u32 q;
        int equivalent;

        index = (rand() * poolSize) / 32768;
        for (;;) {
            card = pool[index];
            index = (index + 1) % poolSize;
            copies = 0;
            length = deck->unk0;
            for (j = 0; j < length; j++) {
                copies += (card == deck->unkc[j]);
            }
            if (copies >= func_020275d8(card)) {
                continue;
            }
            limit = func_02027604(card);
            if (limit == 0 && gameCleared && !usedForbidden) {
                usedForbidden = 1;
                deck->unkc[deck->unk0++] = card;
                break;
            }
            if (copies >= limit) {
                continue;
            }
            equivalent = 0;
            for (q = 0; q < deck->unk0; q++) {
                equivalent += Card_HasSameName(card, deck->unkc[q]);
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
                    deck->unkc[deck->unk0++] = card;
                } else if (Card_IsMonster(card)) {
                    if (monsterPicked >= 30) {
                        continue;
                    }
                    monsterPicked++;
                    deck->unkc[deck->unk0++] = card;
                } else {
                    if (nonMonstersPicked >= 20) {
                        continue;
                    }
                    nonMonstersPicked++;
                    deck->unkc[deck->unk0++] = card;
                }
            } else {
                deck->unkc[deck->unk0++] = card;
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
            for (j = 0; j < deck->unk0; j++) {
                copies += (card == deck->unkc[j]);
            }
            for (j = 0; j < deck->unk4; j++) {
                copies += (card == deck->unkac[j]);
            }
            if (copies >= func_020275d8(card)) {
                continue;
            }
            limit = func_02027604(card);
            if (limit == 0 && gameCleared && !usedForbidden) {
                usedForbidden = 1;
                deck->unkac[deck->unk4++] = card;
                break;
            }
            if (copies >= limit) {
                continue;
            }
            copies = 0;
            for (j = 0; j < deck->unk0; j++) {
                copies += Card_HasSameName(card, deck->unkc[j]);
            }
            for (j = 0; j < deck->unk4; j++) {
                copies += Card_HasSameName(card, deck->unkac[j]);
            }
            if (copies >= 3) {
                continue;
            }
            deck->unkac[deck->unk4++] = card;
            break;
        }
    }
    FreeBlock(pool);
}
