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

extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);

int Ov020_CanActivateShareThePain(Ov020Effect *effect) {
    if (Ov020_CountTributableMonstersExcept(effect->player, -1) == 0) {
        return 0;
    }
    return Ov020_CountTributableMonstersExcept(1 - effect->player, -1) != 0;
}
