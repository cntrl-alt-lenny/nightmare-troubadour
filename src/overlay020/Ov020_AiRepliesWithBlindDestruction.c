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

extern int Ov020_CountMonsters(int player);

int Ov020_AiRepliesWithBlindDestruction(Ov020Effect *effect) {
    int opposingMonsters = Ov020_CountMonsters(1 - effect->player);

    return opposingMonsters > Ov020_CountMonsters(effect->player);
}
