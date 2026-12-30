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
    u8 pad18[0x3fc];
    UnkCard unk414[1];
    u8 pad418[0x3b4];
} UnkPlayer;

extern Unk_Player gOv020_Duel_GraveCount[];
extern UnkPlayer gOv020_Duel[];

extern int func_ov020_02218e78(int fusionId, int card);
extern int Ov020_CanSpecialSummonFromGrave(int player, int fromPlayer, int idx);
extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForCentrifugalField(int player, int unusedCard, int fusionId) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].unk0 > i) {
        do {
            if (func_ov020_02218e78(fusionId, gOv020_Duel[player & 1].unk414[i].id) != 0 &&
                Ov020_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov020_AddToCardList(player, 14, i);
            }
            i++;
        } while (i < gOv020_Duel[player & 1].unk14);
    }
}
