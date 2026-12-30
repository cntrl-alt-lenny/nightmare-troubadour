typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 targets[5];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u32 count;
    u8 pad4[0x7cc - 0x4];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa2c];
    int unkA2C;
    int padA30;
    int unkA34;
} Unk_0228204c;

typedef int (*TargetFilter)(int player, int area);

extern UnkCount data_ov020_02281058[];
extern UnkState data_ov020_02280274;
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int func_ov020_02201f08(int player, int area);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d45b4(int player, int slot, int value);
extern void func_ov020_021ddb08(int player, u16 cardId);
extern void func_ov020_021daea0(int player, int copy);

int Ov020_ResolveTheInexperiencedSpy(Ov020Effect *effect) {
    int side;
    int target = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }
    side = effect->player;
    if (target == side) {
        return 0;
    }
    if (data_ov020_02281058[(1 - side) & 1].count == 0) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        func_ov020_021b8a00(side, 0xf4);
        func_ov020_0222c5a4(func_ov020_02201f08);
        return 0x7f;
    case 0x7f:
        if (func_ov020_0222c4dc() == 0) {
            return 0x80;
        } else {
            int picked = data_ov020_0228204c.unkA2C;
            Ov020CardWord *hand = data_ov020_0228104c[picked & 1].unk158;
            int index = data_ov020_0228204c.unkA34;

            func_ov020_021d45b4(picked, 0xb, hand[index].index * 2 + hand[index].player);
            func_ov020_021ddb08(picked, hand[index].id);
            func_ov020_021daea0(picked, hand[index].index * 2 + hand[index].player);
        }
        return 0;
    }
    return 0;
}
