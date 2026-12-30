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
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x414 - 0x18];
    UnkCard unk414[0xee];
} UnkPlayer;

extern Unk_Player gOv020_Duel_GraveCount[];
extern UnkPlayer gOv020_Duel[];

extern int Ov020_CanSpecialSummonFromGrave(int player, int owner, int idx);
extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForOtherGraveSkullServants(int player, int unused, int card) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].unk0 > i) {
        do {
            if ((gOv020_Duel[player & 1].unk414[i].id == 0xfbe ||
                    gOv020_Duel[player & 1].unk414[i].id == 0x18c5) &&
                    card != gOv020_Duel[player & 1].unk414[i].player +
                            gOv020_Duel[player & 1].unk414[i].index * 2 &&
                    Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk14);
    }
}
