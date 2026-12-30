typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int unk4a4;
} UnkState;

typedef struct {
    u8 pad0[0x9b0];
    int turnPlayer;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern u16 data_ov020_02282ab8[];

extern int Ov020_CanSpecialSummon(int player);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_02238ce8(int player, int effectId, int value);
extern void *Ov020_GetCardWordByCopy(int copy);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveDimensionFusion(Ov020Effect *effect) {
    int side = data_ov020_02280274.unk4a4;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        data_ov020_02280274.unk4a4 = data_ov020_0228204c.turnPlayer;
        effect->targets[2] = Ov020_CanSpecialSummon(0);
        effect->targets[3] = Ov020_CanSpecialSummon(1);
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (effect->targets[side + 2] == 0) {
            return 0x78;
        }
        effect->targets[1] =
                Ov020_CountFreeMonsterZones(side) < Ov020_CountListableCards(side, effect->id, 0)
                ? Ov020_CountFreeMonsterZones(side)
                : Ov020_CountListableCards(side, effect->id, 0);
        if (effect->targets[1] == 0) {
            return 0x78;
        }
        return 0x7e;
    case 0x7e:
        func_ov020_02238ce8(side, effect->id, effect->targets[1]);
        effect->targets[0] = 0;
        return 0x7d;
    case 0x7d:
        if (effect->targets[0] >= effect->targets[1]) {
            return 0x78;
        }
        func_ov020_022410f8(side,
                Ov020_GetCardWordByCopy(data_ov020_02282ab8[effect->targets[0] + 1]), 1, 0);
        effect->targets[0]++;
        return 0x7d;
    case 0x78:
        data_ov020_02280274.unk4a4 = 1 - side;
        if (data_ov020_02280274.unk4a4 != data_ov020_0228204c.turnPlayer) {
            return 0x7f;
        }
        Ov020_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
