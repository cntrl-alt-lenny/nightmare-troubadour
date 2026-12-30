typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4A0;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern void Ov020_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
extern void func_ov020_02238e74(int player, int effectId, int value);
extern void func_ov020_021d5394(int player, int handIndex, int opposing);
extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;

int Ov020_ResolveDiscardFromChosenHand(Ov020Effect *effect) {
    int target = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4A0) {
    case 0x80:
        if (target == effect->player) {
            Ov020_RequestDiscard(target, 1, 0, 0);
            return 0;
        }
        func_ov020_02238e74(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f:
        func_ov020_021d5394(1 - effect->player, data_ov020_02282a4c.unk6C, 1);
        return 0;
    }
    return 0;
}
