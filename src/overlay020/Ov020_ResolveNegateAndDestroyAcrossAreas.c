typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 1;
    u16 activationNegated : 1;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    int player;
    int other;
    u8 pad8[0x14];
    int slot;
    int otherSlot;
} Ov020Battle;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern Ov020Battle gOv020_Battle;
extern UnkPlayer data_ov020_0228104c[];

extern u32 Ov020_FindCard(u32 copy);
extern void func_ov020_021d43d0(int player, int area, int copy);
extern int func_ov020_021d7084(Ov020Effect *effect, int battleSide);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);
extern void Ov020_DestroyHandCard(int player, int index, const Ov020CardWord *card, int opposing);

int Ov020_ResolveNegateAndDestroyAcrossAreas(Ov020Effect *effect, Ov020Effect *previous) {
    u32 packed;
    int kind;

    if (previous == 0) {
        return 0;
    }
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    packed = Ov020_FindCard(previous->copy);
    if (previous->slot <= 10) {
        func_ov020_021d43d0(previous->player, previous->slot, previous->copy);
    }
    kind = ((u16)packed >> 8) & 0xff;
    if ((u8)kind <= 10) {
        if ((u16)(packed >> 16) != 0) {
            func_ov020_021d7084(effect,
                    gOv020_Battle.other == previous->player && gOv020_Battle.otherSlot == previous->slot);
        } else {
            Ov020_DestroySlot(effect, previous->player, previous->slot);
        }
    } else if ((u8)kind == 11) {
        int side = previous->player;
        int index = (packed >> 16) & 0xffff;
        UnkPlayer *row = &data_ov020_0228104c[side & 1];

        Ov020_DestroyHandCard(side, (u16)index, &row->hand[(u16)index], side != effect->player);
    }
    return 0;
}
