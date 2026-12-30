typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u8 pad14[0x298 - 0x14];
    UnkCard unk298[0x14d];
} UnkPlayer;

extern Unk_Player gOv020_Duel_DeckCount[];
extern UnkPlayer gOv020_Duel[];

extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int func_0202ab44(int card);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForSerpentinePrincess(int player) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].unk0 > i) {
        do {
            UnkCard *card = &gOv020_Duel[player & 1].unk298[i];
            int id = card->id;

            if (Card_IsMonster(id) != 0 && (int)Card_GetLevel(id) <= 3 &&
                    func_0202ab44(id) != 0 && Card_IsSpecialSummonOnly(id) == 0 &&
                    Ov020_SlotHasEffectValue(player, 11, 0x12a1,
                            card->player + card->index * 2) == 0) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk10);
    }
}
