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

extern int Card_IsNegationException12D3Or147E(int card);
extern int Card_IsMonster(int id);
extern int Card_IsEffectMonster(int id);
extern int Ov020_CanActivateWithDiscardCost(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_CanActivateDivineWrath(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Card_IsNegationException12D3Or147E(previous->id) != 0) {
        return 0;
    }
    if (Card_IsMonster(previous->id) == 0) {
        return 0;
    }
    if (Card_IsEffectMonster(previous->id) == 0) {
        return 0;
    }
    if (previous->slot == 0xd) {
        return 0;
    }
    return Ov020_CanActivateWithDiscardCost(effect, previous);
}
