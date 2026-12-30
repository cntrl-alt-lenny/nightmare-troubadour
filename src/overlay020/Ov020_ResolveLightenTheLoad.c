typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef int (*TargetFilter)(int player, int area, int index);

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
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
    int targetIndex;
} UnkState;

typedef struct {
    u32 handCount;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x148];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa34];
    int selectedIndex;
} Unk_0228204c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021daea0(int player, int copy);
extern void func_ov020_021d5450(int player, int index, int onTop);
extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void Ov020_QueueDeckShuffle(int player);
extern int Ov020_QueueEffectDraw(int player, int count);
extern int func_ov020_021fbca4(int player, int area, int filter);

int Ov020_ResolveLightenTheLoad(Ov020Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    u32 i;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        i = 0;
        if (i < data_ov020_02281058[player & 1].handCount) {
            do {
                if (Ov020_CountListableCards(player, effect->id, i) != 0) {
                    return 0x7f;
                }
                i++;
            } while (i < data_ov020_0228104c[player & 1].handCount);
        }
        return 0;
    case 0x7f:
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(effect->player,effect->id, func_ov020_021fbca4);
        } else {
            func_ov020_021b8a00(player, 0x1f);
            func_ov020_0222c5a4(func_ov020_021fbca4);
        }
        return 0x7e;
    case 0x7e:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7f;
        }
        data_ov020_02280274.targetIndex = data_ov020_0228204c.selectedIndex;
        return 0x7d;
    case 0x7d: {
        Ov020CardWord *card = &data_ov020_0228104c[player & 1].hand[data_ov020_02280274.targetIndex];

        func_ov020_021daea0(player, card->copyLow + card->copyHigh * 2);
        func_ov020_021d5450(player, data_ov020_02280274.targetIndex, 1);
        return 0x7c;
    }
    case 0x7c:
        Ov020_QueueSetPlayerFlag(player, 2, 0);
        Ov020_QueueDeckShuffle(player);
        return 0x7b;
    case 0x7b:
        Ov020_QueueEffectDraw(effect->player, 1);
        return 0;
    }
    return 0;
}
