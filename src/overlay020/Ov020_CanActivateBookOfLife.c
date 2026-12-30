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

extern int func_ov020_021c9d34(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateBookOfLife(Ov020Effect *effect) {
    if (func_ov020_021c9d34(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 1) != 0;
}
