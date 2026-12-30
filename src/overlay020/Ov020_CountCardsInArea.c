typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    char pad4[0x7c8];
} Unk_Player;

extern Unk_Player gOv020_HandCounts[];
extern Unk_Player gOv020_Duel_DeckCount[];
extern Unk_Player gOv020_Duel_GraveCount[];
extern Unk_Player gOv020_ExtraCounts[];
extern Unk_Player gOv020_RemovedCounts[];
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

int Ov020_CountCardsInArea(int player, int area) {
    switch (area) {
    case 12:
        return gOv020_ExtraCounts[player & 1].unk0;
    case 13:
        return gOv020_Duel_DeckCount[player & 1].unk0;
    case 14:
        return gOv020_Duel_GraveCount[player & 1].unk0;
    case 15:
        return gOv020_RemovedCounts[player & 1].unk0;
    case 11:
        return gOv020_HandCounts[player & 1].unk0;
    }
    return Ov020_GetSlot(player, area)->unk0 != 0;
}
