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
    int unk4a4;
} UnkState;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

extern const int data_ov020_0227674c[];
extern const int data_ov020_02276754[];
extern UnkState data_ov020_02280274;
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_BeginEventGroup(void);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);

int Ov020_ResolveSummonSheepOrLambTokens(Ov020Effect *effect) {
    int count = 0;
    const int *cards = 0;

    switch (effect->id) {
    case 0x12d2:
        cards = data_ov020_02276754;
        count = 4;
        break;
    case 0x1710:
        cards = data_ov020_0227674c;
        count = 2;
        break;
    }
    if (!effect->effectNegated) {
        switch (data_ov020_02280274.unk4a0) {
        case 0x80:
            if (Ov020_CountFreeMonsterZones(effect->player) < count) {
                return 0;
            }
            if (Ov020_CanSpecialSummon(effect->player) == 0) {
                return 0;
            }
            if ((func_ov020_021ca8b8(effect->player, 0xb)->unk14 >> 16) & 1) {
                return 0;
            }
            Ov020_BeginEventGroup();
            data_ov020_02280274.unk4a4 = 0;
            return 0x7f;
        case 0x7f:
            if (data_ov020_02280274.unk4a4 >= count) {
                return 0x7e;
            } else {
                Ov020CardWord record = {0};

                record.id = cards[data_ov020_02280274.unk4a4];
                record.copyLow = effect->player;
                func_ov020_02241118(effect->player, &record, 1, 1, 1);
            }
            data_ov020_02280274.unk4a4++;
            return 0x7f;
        case 0x7e:
            Ov020_EndEventGroup();
            break;
        }
    }
    Ov020_QueueSetPlayerFlag(effect->player, 0x14, 1);
    Ov020_QueueSetPlayerFlag(effect->player, 0x15, 1);
    return 0;
}
