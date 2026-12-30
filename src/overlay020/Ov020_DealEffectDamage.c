typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount) {
    Ov020_QueueLoseLifePointsByEffect(side, amount, side != (effect->player ^ effect->swapPlayer),
            effect->id);
}
