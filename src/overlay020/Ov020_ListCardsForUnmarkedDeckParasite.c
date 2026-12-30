typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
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

extern UnkPlayer gOv020_Duel[];
extern UnkCount gOv020_Duel_DeckCount[];

extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForUnmarkedDeckParasite(int player) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].unk0 > i) {
        do {
            if (gOv020_Duel[player & 1].unk298[i].id == 0x12a1 &&
                !Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                                          gOv020_Duel[player & 1].unk298[i].unk0_13 +
                                              gOv020_Duel[player & 1].unk298[i].unk0_22 * 2)) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk10);
    }
}
