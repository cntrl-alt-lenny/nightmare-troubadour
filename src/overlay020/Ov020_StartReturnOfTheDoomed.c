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

extern void Ov020_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov020_StartReturnOfTheDoomed(Ov020Effect *self) {
    Ov020_RequestDiscardAsCost(self->player, 1, 1, 0);
    return 1;
}
