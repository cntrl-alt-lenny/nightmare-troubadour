typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int unkA04;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);
extern void Ov020_RequestCardListChoice(int player, int effectId, int value);

int Ov020_ChoosePyramidEnergy(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4b0) {
    case 0:
        func_ov020_021b88fc(0x7f, 0x198, 0x199, 0, 0, 15);
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        Ov020_AppendEffectChoice(effect, data_ov020_0228204c.unkA04 + 1);
        Ov020_RequestCardListChoice(1 - effect->player, effect->id, data_ov020_0228204c.unkA04);
        return 1;
    }
    return 0;
}
