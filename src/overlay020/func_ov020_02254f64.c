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

extern int Ov020_AiCompareBoards(int player);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);

int func_ov020_02254f64(Ov020Effect *effect) {
    if (Ov020_AiCompareBoards(effect->player) <= 0) {
        return 0;
    }
    if (Ov020_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    return Ov020_CountMonstersWithFilters(1 - effect->player, 0, 1) == 0;
}
