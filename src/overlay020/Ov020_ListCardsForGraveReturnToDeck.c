typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x7b4];
} UnkPlayer;

extern Unk_Player gOv020_Duel_GraveCount[];
extern UnkPlayer gOv020_Duel[];

extern void Ov020_AddToCardList(int player, int loc, int idx);

void Ov020_ListCardsForGraveReturnToDeck(int player) {
    u32 i = 0;

    if (gOv020_Duel_GraveCount[player & 1].unk0 > i) {
        do {
            Ov020_AddToCardList(player, 14, i);
            i++;
        } while (i < gOv020_Duel[player & 1].unk14);
    }
}
