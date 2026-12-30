typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Card_GetAttack(int id);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveInfernoFireBlast(Ov020Effect *effect) {
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    if (effect->effectNegated) {
        return 0;
    }
    Ov020_DealEffectDamage(effect, 1 - effect->player, Card_GetAttack(0xff8));
    return 0;
}
