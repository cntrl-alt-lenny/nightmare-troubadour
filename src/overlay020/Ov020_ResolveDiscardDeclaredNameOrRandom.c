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
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x158 - 0x10];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];
extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern int Ov020_CountInHand(int player, int cardId);
extern int Card_HasSameName(int first, int second);
extern void func_ov020_021d5394(int player, int handIndex, int opposing);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov020_ResolveDiscardDeclaredNameOrRandom(Ov020Effect *effect, Ov020Effect *previous) {
    u32 i;
    int id = effect->targets[0];

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        return Ov020_CountInHand(1 - effect->player, (u16)id) != 0 ? 0x7f : 0x78;
    case 0x7f:
        i = 0;
        if (i < data_ov020_02281058[(1 - effect->player) & 1].unk0) {
            do {
                if (Card_HasSameName(data_ov020_0228104c[(1 - effect->player) & 1].unk158[i].id, id) != 0) {
                    func_ov020_021d5394(1 - effect->player, i, 1);
                }
                i++;
            } while (i < data_ov020_0228104c[(1 - effect->player) & 1].unkC);
        }
        return 0;
    case 0x78:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        func_ov020_021b8a00(effect->player, 0x11);
        return 0x77;
    case 0x77:
        Ov020_RequestRandomDiscard(effect->player, 0, 1);
        return 0x76;
    case 0x76:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
