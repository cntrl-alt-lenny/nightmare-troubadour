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

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_02232fec(int player);
extern int Ov020_CountMonsters(int player);
extern int Ov020_AiCompareBoards(int player);

int Ov020_AiUsesCyberStein(Ov020Effect *effect) {
    if (Ov020_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (func_ov020_02232fec(effect->player) != 0) {
        if (Ov020_CountMonsters(1 - effect->player) == 0 ||
            Ov020_AiCompareBoards(effect->player) < 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}
