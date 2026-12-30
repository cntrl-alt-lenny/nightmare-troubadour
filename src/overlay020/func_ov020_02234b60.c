typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    UnkCard card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x9e8];
    u32 unk9E8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern UnkCount gOv020_HandCounts[];
extern UnkPlayer gOv020_Duel[];
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_QueueShowCardEffect(int player, int cardId);
extern void Ov020_DiscardHandCard(int player, int handIndex, int opposing);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect, unsigned short sourceCardId);

int func_ov020_02234b60(int turnPlayer) {
    while (data_ov020_0228204c.unk9E8 < 2) {
        int player = turnPlayer ^ data_ov020_0228204c.unk9E8;

        if (Ov020_SlotHasEffect(player, 0xb, 0x1379)) {
            int i;

            for (i = gOv020_HandCounts[player & 1].unk0 - 1; i >= 0; i--) {
                if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379,
                            gOv020_Duel[player & 1].unk158[i].player
                                    + gOv020_Duel[player & 1].unk158[i].index * 2)) {
                    Ov020_QueueShowCardEffect(player, 0x1379);
                    Ov020_DiscardHandCard(player, i, 0);
                }
            }
            for (i = 5; i <= 10; i++) {
                if (Ov020_GetSlot(player, i)->card.id != 0 && Ov020_GetSlot(player, i)->unkC == 0) {
                    if (Ov020_SlotHasEffectValue(player, 0xb, 0x1379,
                                Ov020_GetSlot(player, i)->card.player
                                        + Ov020_GetSlot(player, i)->card.index * 2)) {
                        Ov020_QueueShowCardEffect(player, 0x1379);
                        Ov020_SendSlotToGraveBySourceCardId(player, i, 0, 0x1379);
                    }
                }
            }
            data_ov020_0228204c.unk9E8++;
            return 0;
        }
        data_ov020_0228204c.unk9E8++;
    }
    return 1;
}
