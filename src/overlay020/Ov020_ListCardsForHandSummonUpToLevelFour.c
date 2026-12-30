typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard hand[1];
    u8 pad15c[0x670];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];

extern int Card_IsMonster(int id);
extern int func_ov020_021c6078(int player, int card);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202ab44(int card);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForHandSummonUpToLevelFour(int player, int unusedCard, int handIndex) {
    int id = gOv020_Duel[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (func_ov020_021c6078(player, gOv020_Duel[player & 1].hand[handIndex].unk0_22 * 2 +
            gOv020_Duel[player & 1].hand[handIndex].unk0_13) > 4) {
        return;
    }
    if (Card_IsSpecialSummonOnly(id) != 0) {
        return;
    }
    if (func_0202ab44(id) == 0) {
        return;
    }
    Ov020_AddToCardList(player, 0xb, handIndex);
}
