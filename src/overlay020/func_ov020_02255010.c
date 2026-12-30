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

extern int Ov020_CountSpellsAndTraps(int a);

int func_ov020_02255010(Ov020Effect *effect) {
    int opposingCount = Ov020_CountSpellsAndTraps(1 - effect->player);

    return opposingCount > Ov020_CountSpellsAndTraps(effect->player);
}
