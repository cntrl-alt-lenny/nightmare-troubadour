typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    char pad4[0x10];
    u16 amount;
} Ov020AmountEffect;

typedef struct {
    int lifePoints;
    char pad4[0x7c8];
} UnkPlayer;

extern int Ov020_AiRateLifeGain(int player);
extern UnkPlayer data_ov020_0228104c[];

int Ov020_AiRepliesWithSebeksBlessing(Ov020AmountEffect *effect) {
    u16 *amount = &effect->amount;

    if (Ov020_AiRateLifeGain(effect->player) >= 2) {
        return 1;
    }
    if (data_ov020_0228104c[effect->player & 1].lifePoints <= 1000 || *amount >= 1500) {
        return 1;
    }
    return 0;
}
