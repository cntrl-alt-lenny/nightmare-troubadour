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
    char pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];

int func_ov020_022551ec(Ov020Effect *effect) {
    int player = effect->player;
    int opponent = 1 - player;
    int ownLife, opponentLife;

    player &= 1;
    opponent &= 1;
    ownLife = data_ov020_0228104c[player].lifePoints;
    opponentLife = data_ov020_0228104c[opponent].lifePoints;
    return opponentLife < ownLife + 500;
}
