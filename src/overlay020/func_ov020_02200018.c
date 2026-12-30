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
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[8];
    int chosen;
    u32 unkC;
} Ov020CardList;

extern UnkState data_ov020_02280274;
extern Ov020CardList gOv020_CardList;

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void func_ov020_02241118(int player, Ov020CardWord *card, int faceUp, int position, u32 sourceAndFlags);
extern void func_ov020_02238da8(int player);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02200018(Ov020Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 0) != 0) {
            return 0x7f;
        }
        func_ov020_021b8a00(effect->player, 0xd);
        return 0x7b;
    case 0x7f:
        if (effect->id == 0x136a || effect->id == 0x14dd) {
            gOv020_CardList.chosen = 0;
        } else {
            func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        }
        return 0x7c;
    case 0x7c:
        switch (effect->id) {
        case 0x14dd:
        case 0x152f:
        case 0x17e5:
        case 0x17e6:
            func_ov020_022410f8(effect->player, Ov020_GetChosenListCard(), 1, 0);
            break;
        case 0x136a:
            func_ov020_02241118(effect->player, Ov020_GetChosenListCard(), 0, 1, 0);
            break;
        default:
            func_ov020_02241118(effect->player, Ov020_GetChosenListCard(), 1, 0, 0);
            break;
        }
        return 0x78;
    case 0x7b:
        func_ov020_02238da8(1 - effect->player);
        return 0x78;
    case 0x78:
        Ov020_QueueDeckShuffle(effect->player);
        return 0x64;
    }
    return 0;
}
