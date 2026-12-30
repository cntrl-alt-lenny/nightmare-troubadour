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

extern int Ov020_FindFaceUpSpellOrTrap(int player, int cardId);

int func_ov020_021f3120(Ov020Effect *effect) {
    return Ov020_FindFaceUpSpellOrTrap(1 - effect->player, 0x1102) >= 0;
}
