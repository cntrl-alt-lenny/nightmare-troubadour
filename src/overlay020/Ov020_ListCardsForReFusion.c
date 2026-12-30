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
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x414 - 0x18];
    UnkCard unk414[0xee];
} UnkPlayer;

extern Unk_Player gOv020_Duel_GraveCount[];
extern UnkPlayer gOv020_Duel[];

extern int Card_IsFusion(int id);
extern int Ov020_CanSpecialSummonFromGrave(int player, int owner, int idx);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForReFusion(int player) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].unk0 > i) {
        do {
            if (Card_IsFusion(gOv020_Duel[player & 1].unk414[i].id) != 0 &&
                    Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk14);
    }
}
