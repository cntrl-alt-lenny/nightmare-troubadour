typedef unsigned char u8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player gOv020_Duel_DeckCount[];
extern Unk_Player gOv020_Duel_GraveCount[];
extern Unk_Player data_ov020_02281064[];
extern Unk_Player data_ov020_02281068[];

extern void Ov020_AddToCardList(int player, int loc, int idx);

/* The second parameter is not used. */
void Ov020_ListCardsForEntireSelectedArea(int player, int unused, int loc) {
    int i;
    int count;

    switch (loc) {
    case 14:
        count = gOv020_Duel_GraveCount[player & 1].unk0;
        break;
    case 12:
        count = data_ov020_02281064[player & 1].unk0;
        break;
    case 15:
        count = data_ov020_02281068[player & 1].unk0;
        break;
    case 13:
        count = gOv020_Duel_DeckCount[player & 1].unk0;
        break;
    }

    for (i = 0; i < count; i++) {
        Ov020_AddToCardList(player, loc, i);
    }
}
