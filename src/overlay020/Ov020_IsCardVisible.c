typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x298];
    Ov020CardWord unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

typedef struct {
    UnkPlayer players[2];
    u32 unkF98;
} UnkDuel;

typedef struct {
    u16 unk0[0x7cc / 2];
} Unk_02281758;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    int player;
    int other;
    int direct;
    int padC[4];
    int slot;
    int otherSlot;
} Ov020Battle;

extern UnkDuel data_ov020_0228104c;
extern Unk_02281758 data_ov020_02281758[];
extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 data_ov020_0227f9c0;
extern Unk_021ca8b8 data_ov020_0227f9d8;
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern int func_ov020_021c5de4(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_IsCardVisible(int player, int area, int index) {
    int slot;
    Unk_021ca8b8 *saved;

    switch (area) {
    case 12:
        return 0;
    case 13: {
        Ov020CardWord *card = &data_ov020_0228104c.players[player & 1].unk298[index];
        return Ov020_SlotHasEffectValue(player, 0xb, 0x12a1, card->index * 2 + card->player)
                ^ ((data_ov020_0228104c.unkF98 >> 2) & 1);
    }
    case 14:
        return 1;
    case 15: {
        int value = data_ov020_02281758[player & 1].unk0[index];
        switch (value & 0xff) {
        case 0x80:
            return 0;
        case 0x40:
            return (((value >> 8) & 0xff) >> 1) & 1;
        default:
            return 1;
        }
    }
    case 11:
        if (player == gOv020_DuelInfo.localPlayer || func_ov020_021c5de4(player) != 0) {
            return 1;
        }
        return 0;
    }
    slot = area + index;
    if (slot > 10) {
        if (player == gOv020_Battle.player && area == gOv020_Battle.slot) {
            saved = &data_ov020_0227f9c0;
        } else {
            saved = &data_ov020_0227f9d8;
        }
        return saved->unkC;
    }
    return func_ov020_021ca8b8(player, slot)->unkC;
}
