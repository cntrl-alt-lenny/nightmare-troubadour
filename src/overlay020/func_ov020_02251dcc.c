typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    int lifePoints;
    char pad4[8];
    int handCount;
    char pad10[0x7bc];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021c3eac(int player);

int func_ov020_02251dcc(Ov020Effect *effect) {
    int opponent;
    int cardCount;
    int firstFieldCount = func_ov020_021c3eac(0);

    cardCount = func_ov020_021c3eac(1);
    opponent = (1 - effect->player) & 1;
    cardCount = firstFieldCount + cardCount + data_ov020_0228104c[0].handCount + data_ov020_0228104c[1].handCount;
    return data_ov020_0228104c[opponent].lifePoints <= cardCount * 300;
}
