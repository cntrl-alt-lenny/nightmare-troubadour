typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x298 - 0x14];
    UnkCard unk298[(0x7cc - 0x298) / 4];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);
extern int Card_HasSameName(int first, int second);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

void Ov020_RefreshProhibitionExceptions(int player, int slot) {
    int side, otherSlot, declaredId;
    int copy;
    UnkCard *deckCard;
    UnkPlayer *row;
    int deckIndex, deckPlayer;

    if (Ov020_GetSlot(player, slot)->unk0 != 0x1368) {
        return;
    }
    declaredId = Ov020_GetSlot(player, slot)->unk10;
    Ov020_QueueRemoveSlotEffect(player, slot, 0x1368, 1);
    for (side = 0; side < 2; side++) {
        for (otherSlot = 0; otherSlot <= 10; otherSlot++) {
            if (Card_HasSameName(Ov020_GetSlot(side, otherSlot)->unk0, declaredId) != 0) {
                Ov020_QueueAddSlotEffect(player, slot, 0x1368, 3,
                        (u16)(Ov020_GetSlot(side, otherSlot)->unk0_13 +
                              Ov020_GetSlot(side, otherSlot)->unk0_22 * 2));
            }
        }
    }
    if (declaredId != 0x12a1) {
        return;
    }
    for (deckPlayer = 0; deckPlayer < 2; deckPlayer++) {
        row = &gOv020_Duel[deckPlayer & 1];
        deckIndex = 0;
        if (deckIndex < row->unk10) {
            deckCard = row->unk298;
            do {
                copy = deckCard->unk0_13 + deckCard->unk0_22 * 2;
                if (Ov020_SlotHasEffectValue(deckPlayer, 11, 0x12a1, copy) != 0) {
                    Ov020_QueueAddSlotEffect(player, slot, 0x1368, 3, (u16)copy);
                }
                deckCard++;
                deckIndex++;
            } while (deckIndex < row->unk10);
        }
    }
}
