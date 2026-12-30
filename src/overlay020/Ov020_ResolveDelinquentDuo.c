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
    u16 unk6;
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

extern UnkState data_ov020_02280274;
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);
extern void Ov020_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

int Ov020_ResolveDelinquentDuo(Ov020Effect *effect) {
    int player = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        Ov020_RequestRandomDiscard(player, 1, 1);
        return 0x7f;
    case 0x7f:
        Ov020_RequestDiscard(player, 1, 0, 1);
        return 0x7e;
    }
    return 0;
}
