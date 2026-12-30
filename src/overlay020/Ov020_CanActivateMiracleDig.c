typedef unsigned short u16;

typedef struct {
    u16 card;
    u16 player : 1;
} Ov020Effect;

extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateMiracleDig(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->card, 0) >= 5;
}
