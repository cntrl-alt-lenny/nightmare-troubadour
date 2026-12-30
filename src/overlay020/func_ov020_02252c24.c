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

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanStillEnterBattlePhase(int player);

int func_ov020_02252c24(Ov020Effect *effect) {
    int count = Ov020_CountListableCards(effect->player, effect->id, 0);
    int zones = Ov020_CountFreeMonsterZones(effect->player);

    if (Ov020_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (count >= zones) {
        count = zones;
    }
    return count >= 2;
}
