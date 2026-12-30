typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Ov020Effect {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern void Ov020_QueueAddPlayerEffect(int player, int id, int arg2, int arg3);
extern int Ov020_ResolveNegateAndDestroyEffect(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ResolveCursedSealOfTheForbiddenSpell(Ov020Effect *effect, Ov020Effect *previous) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_QueueAddPlayerEffect(1 - effect->player, effect->id, 5, previous->id);
        return 0x7f;
    case 0x7f:
        Ov020_ResolveNegateAndDestroyEffect(effect, previous);
        break;
    }
    return 0;
}
