typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x284];
    UnkCard unk298[0x14d];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_0228105c[];

extern int Card_IsMonster(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void func_ov020_022222b8(int player, int loc, int idx);

void Ov020_ListCardsForWitchOfTheBlackForest(int player) {
    u32 i = 0;
    UnkCard *card;

    if (data_ov020_0228105c[player & 1].unk0 > i) {
        card = data_ov020_0228104c[player & 1].unk298;
        do {
            if (Card_IsMonster(card->id) && Card_GetDefenceOrUnknown(card->id) <= 1500 &&
                    !Ov020_SlotHasEffectValue(player, 11, 0x12a1, card->player + (card->index << 1))) {
                func_ov020_022222b8(player, 13, i);
            }
            i++;
            card++;
        } while (i < data_ov020_0228104c[player & 1].unk10);
    }
}
