typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} UnkCard;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_022410f8(int player, UnkCard *card, int arg2, u32 arg3);
extern void Ov020_EndEventGroup(void);

int func_ov020_0220d864(Ov020Effect *effect) {
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(effect->player) < 2) {
            return 0;
        }
        data_ov020_02280274.unk4a4 = 0;
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (data_ov020_02280274.unk4a4 < 2) {
            UnkCard card = {0};

            card.id = 0x1422;
            card.player = effect->player;
            func_ov020_022410f8(effect->player, &card, 1, 1);
            data_ov020_02280274.unk4a4++;
            return 0x7f;
        }
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
