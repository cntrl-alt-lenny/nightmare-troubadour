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

extern int Ov020_CountFaceUpCardsOf(int player, int id);

int Ov020_CanActivateOjamaDeltaHurricane(Ov020Effect *effect) {
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x1681) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x16b3) == 0) {
        return 0;
    }
    return Ov020_CountFaceUpCardsOf(effect->player, 0x16b4) != 0;
}
