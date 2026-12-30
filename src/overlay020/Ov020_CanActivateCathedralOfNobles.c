typedef unsigned short u16;

typedef struct {
    u16 card;
    u16 player : 1;
} Ov020Effect;

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateCathedralOfNobles(Ov020Effect *effect) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov020_CountActiveCards(0x1332) <= 0;
}
