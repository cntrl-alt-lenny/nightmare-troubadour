/* func_ov020_021bfaa0, Ov002_ShuffleDeck: the same with two uses of one array. */
typedef struct { unsigned int word; } Card;
typedef struct { unsigned int f0[4], deckCount, f14[(0x298 - 0x14) / 4]; Card deck[(0x7cc - 0x298) / 4]; } Player;
extern Player data_ov020_0228104c[2];
extern int func_ov020_021bbe3c(int n);
extern void func_ov020_021be64c(Card *a, Card *b);
#define PLAYER data_ov020_0228104c[player & 1]

void func_ov020_021bfaa0(int player) {
#ifndef OTHER
    int i;

    for (i = PLAYER.deckCount - 1; i >= 0; i--) {
        int other = func_ov020_021bbe3c(i + 1);
        func_ov020_021be64c(&PLAYER.deck[i], &PLAYER.deck[other]);
    }
#else
    int i = PLAYER.deckCount - 1;
    Card *deck;

    if (i < 0) {
        return;
    }
    deck = PLAYER.deck;
    do {
        int other = func_ov020_021bbe3c(i + 1);
        func_ov020_021be64c(&deck[i], &deck[other]);
        i--;
    } while (i >= 0);
#endif
}
