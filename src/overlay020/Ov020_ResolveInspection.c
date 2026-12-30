typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    Unk_Card card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x158];
    Unk_Card unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

extern UnkCount gOv020_HandCounts[];
extern UnkPlayer gOv020_Duel[];
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern unsigned int Ov020_Random(unsigned int upperBound);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_QueueShowTargetCopy(int player, int area, int value);
extern void func_ov020_021ddb08(int player, u16 card);
extern void Ov020_QueueShowHandCard(int player, int copy);

int Ov020_ResolveInspection(Ov020Effect *effect) {
    int handIndex;
    int id;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
            (Ov020_GetSlot(effect->player, effect->slot)->card.index << 1)) {
        return 0;
    }
    if (gOv020_HandCounts[(1 - effect->player) & 1].unk0 != 0) {
        handIndex = Ov020_Random(gOv020_HandCounts[(1 - effect->player) & 1].unk0);
        id = Ov020_GetRawCardIdAt(1 - effect->player, 11, handIndex);
        Ov020_QueueCommand((u16)(((1 - effect->player) ? 0x8000 : 0) | 0x51), 0, 0, 0);
        Ov020_QueueShowTargetCopy(1 - effect->player, 11,
                gOv020_Duel[(1 - effect->player) & 1].unk158[handIndex].player +
                (gOv020_Duel[(1 - effect->player) & 1].unk158[handIndex].index << 1));
        func_ov020_021ddb08(1 - effect->player, id);
        Ov020_QueueShowHandCard(1 - effect->player,
                gOv020_Duel[(1 - effect->player) & 1].unk158[handIndex].player +
                (gOv020_Duel[(1 - effect->player) & 1].unk158[handIndex].index << 1));
    }
    return 0;
}
