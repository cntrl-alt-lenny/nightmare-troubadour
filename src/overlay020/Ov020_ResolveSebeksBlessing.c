typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    char pad6[0xe];
    u16 values[2];
} Ov020Effect;

extern void Ov020_QueueGainLifePoints(int side, int amount);

int Ov020_ResolveSebeksBlessing(Ov020Effect *effect) {
    u16 *values = effect->values;

    if (effect->effectNegated) {
        return 0;
    }
    Ov020_QueueGainLifePoints(effect->player, values[0]);
    return 0;
}
