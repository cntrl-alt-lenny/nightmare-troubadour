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

extern void Ov020_RequestRandomHandIndexOrRemoval(int player, int count);

int Ov020_StartChooseTwoRandomHandCards(Ov020Effect *effect) {
    Ov020_RequestRandomHandIndexOrRemoval(effect->player, 2);
    return 1;
}
