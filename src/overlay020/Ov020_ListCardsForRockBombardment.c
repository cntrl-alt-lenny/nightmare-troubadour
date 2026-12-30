typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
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

extern u32 Card_GetType(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForRockBombardment(int player) {
    u32 i = 0;

    if (gOv020_Duel_DeckCount[player & 1].unk0 > i) {
        do {
            if (Card_GetType(gOv020_Duel[player & 1].unk298[i].id) == 6) {
                Ov020_AddToCardList(player, 13, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk10);
    }
}
