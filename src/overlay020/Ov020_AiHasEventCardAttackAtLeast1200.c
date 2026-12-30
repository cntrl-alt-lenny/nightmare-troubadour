typedef unsigned char u8;

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
} Ov020Effect;

extern int func_ov020_021bdbe4(int idx);
extern int Card_GetAttack(int id);

int Ov020_AiHasEventCardAttackAtLeast1200(Ov020Effect *effect) {
    return Card_GetAttack(func_ov020_021bdbe4(effect->unk14)) >= 1200;
}
