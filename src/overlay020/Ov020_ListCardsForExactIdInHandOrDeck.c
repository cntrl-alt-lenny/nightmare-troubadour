typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0xc];
    u32 unkc;
    u32 unk10;
    u8 pad14[0x144];
    UnkCard unk158[0x50];
    UnkCard unk298[0x14d];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer gOv020_Duel[];
extern UnkCount gOv020_HandCounts[];
extern UnkCount gOv020_Duel_DeckCount[];

extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForExactIdInHandOrDeck(int player, int unused, int card) {
    u32 i = 0;

    if (gOv020_HandCounts[player & 1].unk0 > i) {
        do {
            if (card == gOv020_Duel[player & 1].unk158[i].id) {
                Ov020_AddToCardList(player, 11, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unkc);
    }
    i = 0;
    if (gOv020_Duel_DeckCount[player & 1].unk0 > i) {
        do {
            if (card == gOv020_Duel[player & 1].unk298[i].id) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk10);
    }
}
