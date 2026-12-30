typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov020_ResolveSummonNamedListChoice(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ResolveMarkPlayerAndSummonFromList(Ov020Effect *effect, Ov020Effect *previous) {
    if (data_ov020_02280274.unk4a0 != 1) {
        return Ov020_ResolveSummonNamedListChoice(effect, previous);
    }
    Ov020_QueueAddPlayerEffect(effect->player ^ effect->swapPlayer, effect->id, 1, 0);
    return 0;
}
