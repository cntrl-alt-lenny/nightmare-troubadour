typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
} UnkState;

typedef struct {
    u8 pad0[0xa04];
    int unka04;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
} Unk_02282a4c;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkCount data_ov020_02281058[];

extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_AskForCoinChoice(int text);
extern void func_ov020_02238c34(int player, int slot, int count, int prediction);
extern int Ov020_QueueEffectDraw(int player, int count);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveGamble(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (gOv020_PlayerTypes[effect->player] == 1) {
            data_ov020_0228204c.unka04 = Ov020_Random(2);
        } else {
            Ov020_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        func_ov020_02238c34(effect->player, effect->slot, 1, data_ov020_0228204c.unka04 == 0);
        return 0x7e;
    case 0x7e:
        if (data_ov020_02282a4c.unk6e) {
            u32 player = effect->player;
            u32 handCount = data_ov020_02281058[player & 1].unk0;

            if (handCount < 5) {
                Ov020_QueueEffectDraw(player, 5 - handCount);
            }
        } else {
            Ov020_QueueAddPlayerEffect(effect->player, effect->id, 0x21, 0);
        }
        return 0xa;
    default:
        return 0;
    }
}
