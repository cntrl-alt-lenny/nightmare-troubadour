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

extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanSpecialSummon(int player);

int Ov020_CanActivateSpecialSummonByTribute(Ov020Effect *effect) {
    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
