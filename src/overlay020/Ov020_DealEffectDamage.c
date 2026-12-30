typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

extern int func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);

int Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount) {
    return func_ov020_021dd8cc(side, amount, side != (effect->player ^ effect->swapPlayer),
            effect->id);
}
