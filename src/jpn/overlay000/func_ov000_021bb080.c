#include <nitro/mi.h>
#include "../game/named_deck.h"
#include "../game/ov000_shared.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u32 func_ov000_021baee4(void);
extern void func_ov000_021bacb0(u32 value);
extern int func_ov000_021ba7e8(int id);
extern int func_ov000_021bac44(int id, int index);
extern u32 func_ov000_021ba710(int id, int index);
extern int Card_GetFrame(int id);

void func_ov000_021bb080(NamedDeck *arg0) {
    DeckCards *deck;
    u32 value;
    int i, j, id, count;

    value = func_ov000_021baee4();
    if (value)
        func_ov000_021bacb0(value);
    MI_CpuClear32(deck = &arg0->deck, sizeof(DeckCards));
    arg0->deck.count = 0;
    deck->fusionCount = 0;
    deck->sideCount = 0;
    for (i = 0; i < func_ov000_021ba7e8(1); i++) {
        id = func_ov000_021bac44(1, i);
        count = func_ov000_021ba710(1, i);
        if (Card_GetFrame(id) == 2) {
            for (j = 0; j < count; j++)
                deck->fusion[deck->fusionCount++] = id;
        } else {
            for (j = 0; j < count; j++)
                deck->cards[deck->count++] = id;
        }
    }
    for (i = 0; i < func_ov000_021ba7e8(2); i++) {
        id = func_ov000_021bac44(2, i);
        count = func_ov000_021ba710(2, i);
        for (j = 0; j < count; j++)
            deck->side[deck->sideCount++] = id;
    }
}
