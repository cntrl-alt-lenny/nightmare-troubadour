typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

extern UnkState data_ov020_02280274;

extern int Ov020_GetFittingSlots(Ov020Effect *effect);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);
extern unsigned int func_ov020_021da6f8(unsigned int value);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);
extern void Ov020_QueueGainLifePoints(int player, int amount);

int Ov020_ResolveDestroyAndCountForLifeChange(Ov020Effect *effect) {
    int mask;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        mask = Ov020_GetFittingSlots(effect);
        data_ov020_02280274.unk4a4 = func_ov020_021da6f8(mask & Ov020_DestroySlots(effect, mask));
        return 0x7f;
    case 0x7f:
        switch (effect->id) {
        case 0x14aa:
            Ov020_DealEffectDamage(effect, 1 - effect->player, data_ov020_02280274.unk4a4 * 500);
            break;
        case 0x16d7:
            Ov020_DealEffectDamage(effect, 1 - effect->player, data_ov020_02280274.unk4a4 * 300);
            break;
        case 0x1665:
            Ov020_QueueGainLifePoints(effect->player, data_ov020_02280274.unk4a4 * 800);
            break;
        case 0x170f:
            Ov020_QueueGainLifePoints(effect->player, data_ov020_02280274.unk4a4 * 500);
            break;
        case 0x18dc:
            Ov020_DealEffectDamage(effect, 1 - effect->player, data_ov020_02280274.unk4a4 * 300);
            break;
        }
        return 0;
    }
    return 0;
}
