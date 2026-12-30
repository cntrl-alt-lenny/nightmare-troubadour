typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x3fc];
    UnkCard unk414[0xee];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkPlayer gOv020_Duel[];
extern UnkCount gOv020_Duel_GraveCount[];

extern int Card_IsMonster(int id);
extern u32 Card_GetAttribute(int id);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForSameAttributeGraveMonsters(int player, int card) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].unk0 > i) {
        do {
            int id = gOv020_Duel[player & 1].unk414[i].id;

            if (Card_IsMonster(id) && Card_GetAttribute(id) == Card_GetAttribute(card)) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk14);
    }
}
